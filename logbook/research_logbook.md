## Step 1 — K-mer extraction from a read
### Foundation of everything else

**What**  
Given a DNA sequence (string), extract all k-mers of length k
as encoded uint64_t integers using the binary encoding (A=00, C=01, G=10, T=11).
Use a sliding window of 1 position at a time (no skip yet).

**Why now**  
Every subsequent hypothesis operates on encoded k-mers.
Without a correct, tested extractor, nothing else is reliable.

**Validates**  
- Binary encoding of nucleotides works correctly
- Round-trip encoding/decoding is lossless
- Sliding window produces the right number of k-mers (n - k + 1)

**Output**  
A tested function: `extract_kmers(sequence, k) → list of uint64_t`

**Before moving on**  
Round-trip test passes on at least 10 sequences of varying length.
Edge cases tested: k = sequence length, k = 1, sequences with all 4 nucleotides, K > sequences.


### Objective

Given a DNA sequence (string), extract all k-mers of length k

### Reasoning

so each nucleotide must be encoded from char to two bits. Not only because it's a standart but because it's easier to apply mathematical solution on int. 
We need to verify that no silent bit-level modifications are taking place. 


kmer extractor, should allow two options : 
    - strict
    - tolerant

Strict will reject the read if at least one kmer is invalid. 

Extractor, should return a vector of Kmer, it's a boundary between reading and indexing. We need a real contract between each module, not an array on int. 

Extractor should take a read as input. This allow to get multiple source of read possible and give more flexibility to extractor. 

Extractor can skip if an error is detected in a READ. skip formula is 
I = I + J +1 
Where : 
I = current index in read
J = error index in kmer

### Decision

- Stored as char internally, encoded on demand → minimise storage
- explicit constructors → no silent conversions
- explicit cast operators → no implicit conversions
- Round-trip XOR validation → guarantee no silent bit flip
- using classic string
- throw exception 

### Results

- [x] Nucleotide encode/decode — tests green
- [x] Kmer encode/decode — tests green
- [x] KmerExtractor sliding window — tests green
- [x] Benchmark — strict+naive k=31 : 31 635 ns / 781 042 ns (perfect/nanopore)

### Open questions

- What happens when string_view is used instead of string?
- What happens when an error code is used instead of an exception?

### Observation

Object implementation is not a ram problem in bioinformatics. But manipulating a list of object is less compact than an u_int64_t. So When we're implementing K-mer, we need to represent K-mer as an u_int64 and transform bit at position N and N+1 into Nucleotide object. 

The Boyer-Moore inspired skip heuristic does not appear effective in a context combining exceptions and substring allocation.
Three possible explanations:

- the skip itself provides no performance gain
- the gain is masked by the cost of throwing exceptions
- the gain is masked by the cost of substr allocation

## 08/04/2026

### Observation :
Exceptions carry a significant performance cost compared to error codes. A system allowing clean skip testing without exceptions needs to be designed. The first attempt failed, using negative values on unsigned integers is not possible.


## 09/04/2026 : 

### Observation : 
Following previous tests, the first attempt at an exception-free implementation failed — using negative values as sentinels is not possible on unsigned types (`uint64_t`).
A new strategy is defined: enriching existing objects with a single `uint8_t` field serving the dual role of error index (`[0, KMER_SIZE-1]`) and success sentinel (`KMER_SIZE`). This value lives only on the stack during transitions between modules and does not impact final storage.
In parallel, a `uint8_t` bitfield is introduced to encode the object state and enforce status validation before value access. Any violation raises a logic exception. This mechanism guarantees interface safety in an open source context.

### Decision : 
- A `uint8_t` is used to carry the error index. The value `KMER_SIZE` serves as the validity sentinel for the Kmer.
- A `uint8_t` bitfield encodes the Kmer state, allowing both state tracking and error cause identification.


## 13/04/2026 : 
- While working on understanding HPC, it becomes interesting to note that a k-mer may be absent from an index, but its RC could be present. With the goal of preserving RAM usage, one can imagine using the RC of a k-mer that does not match the index, to check whether its RC is present. However, if a k-mer already matches, the RC should not be used to avoid a double match that would give too much weight to that k-mer.

RC of a k-mer — binary computation
Given a k-mer encoded as uint64_t with A=00, C=01, G=10, T=11 :
Step 1 — Complement
Apply bitwise NOT on each 2-bit pair.
A (00) ↔ T (11), C (01) ↔ G (10).
Concretely : bitwise NOT on the full uint64_t, then mask to keep only the 2*KMER_SIZE significant bits.
Step 2 — Reverse
Reorder the k 2-bit pairs from last to first using shifts (<<, >>) and OR (|).
Properties

Pure function on uint64_t — no allocation, no memory cost
Computable on-the-fly at query time
Only applied when a k-mer produces zero match in the index

Usage rule

No match → compute RC and query the index once more
Partial or full match → RC is not queried (prevents double contribution to the vote score)

## 23/05/2026

HPC implementation yielded approximately 20% time improvement over a naive approach on a synthetic read with a 5% homopolymer rate.

This result raises an important question:

- If HPC is considered a standard preprocessing step, it falls outside the T2 thesis scope — it simply contributes to making standard tools accessible in resource-constrained settings.

- If HPC is not considered standard, and is required for accessibility in resource-constrained settings, this would imply accepting a reduction in processing quality compared to what is available in well-resourced environments.

The academic positioning of HPC therefore needs to be investigated.

Tests on these same reads show that the extraction mode and skip type are irrelevant for Nanopore reads, as they assume a base can fall outside the standard nucleotide alphabet. Nanopore errors are however duplications rather than exotic nucleotides.