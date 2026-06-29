#!/usr/bin/env python3
"""Telecharge un fichier FASTQ d'exemple (reads Nanopore) pour le developpement.

Deux facons de designer la source :
  - un preset : un jeu de donnees connu et pret a l'emploi (voir PRESETS)
  - un accession ENA/SRA : l'URL du .fastq.gz est resolue via l'API ENA

Par defaut, seuls les N premiers reads sont conserves : ces jeux font souvent
plusieurs Go gzippes, on en extrait un petit fichier exploitable sans tout
telecharger. Le flux gzip est decompresse a la volee et coupe des que la
limite est atteinte (le reste du fichier distant n'est jamais lu).

Aucune dependance externe : bibliotheque standard uniquement.

Exemples :
    # 50 000 reads du jeu Zymo Nanopore (defaut)
    python fetch_fastq.py

    # 10 000 reads, fichier de sortie nomme
    python fetch_fastq.py --max-reads 10000 -o sample.fastq

    # depuis un accession ENA/SRA
    python fetch_fastq.py --accession SRR12763791 --max-reads 5000

    # tout le fichier, sans le decompresser (copie gzip brute)
    python fetch_fastq.py --max-reads 0 --keep-gzip -o full.fastq.gz
"""

from __future__ import annotations

import argparse
import gzip
import json
import shutil
import sys
import urllib.request
from pathlib import Path

# Jeux de donnees prets a l'emploi.
# zymo-r103 : ZymoBIOMICS even mock community, Oxford Nanopore GridION R10.3
#             (Loman Lab). Contient les erreurs d'insertion/deletion typiques
#             du Nanopore, pertinentes pour la compression d'homopolymeres.
PRESETS: dict[str, str] = {
    "zymo-r103": "https://nanopore.s3.climb.ac.uk/mock/"
    "Zymo-GridION-EVEN-3Peaks-R103-merged.fq.gz",
}

# API ENA renvoyant les chemins FTP/HTTPS des fichiers fastq d'un accession.
ENA_API = "https://www.ebi.ac.uk/ena/portal/api/filereport"

# Taille des blocs lus lors d'une copie brute (octets).
COPY_CHUNK = 1 << 20  # 1 Mo


def find_project_root() -> Path:
    """Remonte depuis ce script jusqu'a trouver la racine du projet.

    La racine est identifiee par la presence d'un dossier ".git". Si aucun
    n'est trouve, on retombe sur le dossier contenant ce script.
    """
    here = Path(__file__).resolve()
    for parent in (here.parent, *here.parents):
        if (parent / ".git").exists():
            return parent
    return here.parent


def data_dir() -> Path:
    """Dossier 'data' a la racine du projet (cree s'il n'existe pas)."""
    target = find_project_root() / "data"
    target.mkdir(parents=True, exist_ok=True)
    return target


def resolve_ena_fastq_urls(accession: str) -> list[str]:
    """Resout un accession ENA/SRA vers la liste de ses URLs fastq (https).

    Args:
        accession: identifiant ENA/SRA (ex. "SRR12763791", "ERR5455028").

    Returns:
        Liste d'URLs https vers les fichiers .fastq.gz associes.

    Raises:
        RuntimeError: si l'API ne renvoie aucun fichier fastq.
    """
    query = (
        f"{ENA_API}?accession={accession}"
        "&result=read_run&fields=fastq_ftp&format=json"
    )
    with urllib.request.urlopen(query) as response:
        records = json.load(response)

    paths: list[str] = []
    for record in records:
        field = record.get("fastq_ftp", "")
        paths.extend(part for part in field.split(";") if part)

    if not paths:
        raise RuntimeError(
            f"Aucun fichier fastq trouve pour l'accession '{accession}'."
        )

    # L'API renvoie des chemins de la forme "ftp.sra.ebi.ac.uk/vol1/...",
    # accessibles aussi en https sur le meme hote.
    return [f"https://{path}" for path in paths]


def copy_raw(url: str, dest: Path) -> None:
    """Copie le contenu distant tel quel, sans decompression."""
    with urllib.request.urlopen(url) as response, dest.open("wb") as out:
        shutil.copyfileobj(response, out, COPY_CHUNK)


def download_truncated(url: str, dest: Path, max_reads: int) -> int:
    """Telecharge un FASTQ en ne gardant que les premiers reads.

    Le flux est decompresse a la volee si l'URL se termine par ".gz". On lit
    ligne par ligne ; un read FASTQ occupe 4 lignes (entete, sequence, '+',
    qualites). Des que max_reads reads sont ecrits, la lecture s'arrete.

    Args:
        url: URL du fichier fastq (gzippe ou non).
        dest: chemin du fichier de sortie (FASTQ non compresse).
        max_reads: nombre de reads a conserver (doit etre > 0).

    Returns:
        Nombre de reads effectivement ecrits.
    """
    response = urllib.request.urlopen(url)
    stream = gzip.GzipFile(fileobj=response) if url.endswith(".gz") else response

    reads_written = 0
    line_in_record = 0
    with dest.open("wb") as out:
        for line in stream:
            out.write(line)
            line_in_record += 1
            if line_in_record == 4:
                line_in_record = 0
                reads_written += 1
                if reads_written >= max_reads:
                    break

    stream.close()
    response.close()
    return reads_written


def resolve_source(args: argparse.Namespace) -> str:
    """Determine l'URL source a partir des arguments."""
    if args.url:
        return args.url
    if args.accession:
        urls = resolve_ena_fastq_urls(args.accession)
        if len(urls) > 1:
            print(
                f"Accession multi-fichiers, utilisation du premier : {urls[0]}",
                file=sys.stderr,
            )
        return urls[0]
    return PRESETS[args.preset]


def default_output(args: argparse.Namespace, keep_gzip: bool) -> Path:
    """Construit un nom de fichier de sortie par defaut."""
    if args.url:
        stem = "sample"
    elif args.accession:
        stem = args.accession
    else:
        stem = args.preset
    suffix = ".fastq.gz" if keep_gzip else ".fastq"
    return data_dir() / f"{stem}{suffix}"


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Telecharge un FASTQ d'exemple (Nanopore) pour le dev.",
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    source = parser.add_mutually_exclusive_group()
    source.add_argument(
        "--preset",
        choices=sorted(PRESETS),
        default="zymo-r103",
        help="jeu de donnees pret a l'emploi (defaut : zymo-r103).",
    )
    source.add_argument(
        "--accession",
        help="accession ENA/SRA (ex. SRR12763791).",
    )
    source.add_argument(
        "--url",
        help="URL directe d'un fichier .fastq ou .fastq.gz.",
    )
    parser.add_argument(
        "--max-reads",
        type=int,
        default=50_000,
        help="nombre de reads a conserver (0 = tout le fichier). Defaut : 50000.",
    )
    parser.add_argument(
        "--keep-gzip",
        action="store_true",
        help="ne pas decompresser : copie brute du .gz (incompatible avec une "
        "troncature, donc force --max-reads 0).",
    )
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        help="fichier de sortie (un nom est deduit de la source par defaut).",
    )
    args = parser.parse_args()

    keep_gzip = args.keep_gzip
    if keep_gzip and args.max_reads != 0:
        print(
            "--keep-gzip implique une copie complete : --max-reads force a 0.",
            file=sys.stderr,
        )
        args.max_reads = 0

    url = resolve_source(args)
    dest = args.output or default_output(args, keep_gzip)
    dest.parent.mkdir(parents=True, exist_ok=True)

    print(f"Source : {url}", file=sys.stderr)
    print(f"Sortie : {dest}", file=sys.stderr)

    if args.max_reads <= 0:
        print("Copie complete en cours...", file=sys.stderr)
        copy_raw(url, dest)
        print(f"Termine : {dest} ({dest.stat().st_size} octets).", file=sys.stderr)
    else:
        print(f"Extraction des {args.max_reads} premiers reads...", file=sys.stderr)
        written = download_truncated(url, dest, args.max_reads)
        print(
            f"Termine : {written} reads ecrits dans {dest} "
            f"({dest.stat().st_size} octets).",
            file=sys.stderr,
        )


if __name__ == "__main__":
    main()