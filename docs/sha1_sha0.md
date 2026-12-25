# SHA-1

The implementation standard of SHA-1 (Secure Hash Algorithm 1) is mainly defined by FIPS PUB 180-4(Secure Hash Standard), published by the National Institute of Standards and Technology(NIST). Here are the key points of its core implementation standard:

## Algorithm Overview

- SHA-1 is a cryptographic hash function that takes an arbitrary-length message as input and outputs a fixed 160-bit(20 bytes) hash value
- Based on the Merkle–Damgård structure, iteratively processes 512-bit message blocks

## Message preprocessing

- Padding: Append a `1` bit to the end of the message, then `0` bits until the length meets `≡ 448 (mod 512)`
- length append: Appends 64 bits of the original message length in big-endian order at the end
- The padded message length is an integral multiple of 512 bits

## Initial hash value

Five 32-bit initial values:

```txt
H0 = 0x67452301
H1 = 0xEFCDAB89
H2 = 0x98BADCFE
H3 = 0x10325476
H4 = 0xC3D2E1F0
```

## Main loop

For each 512-bit block:

- Split the block into 16 32-bit big-endian words `W[0..15]`
- Expanded to 80 words: `W[t] = ROTL1(W[t - 3] ⊕ W[t - 8] ⊕ W[t - 14] ⊕ W[t - 16])`, `t = 16..79`
- 80 iterations, each using a different nonlinear function `f` and constant `K`:
    - Round 0-19: `f = (b & c) | (~b & d)`, `K = 0x5A827999`
    - Round 20-39: `f = b ⊕ c ⊕ d`, `K = 0x6ED9EBA1`
    - Round 40-59: `f = (b & c) | (b & d) | (c & d)`, `K = 0x8F1BBCDC`
    - Round 60-79: `f = b ⊕ c ⊕ d`, `K = 0xCA62C1D6`
- Update every round: `temp = ROTL5(a) + f + e + K + W[t]`, then the shift register is updated.

## Output

The five working variables are added back to their initial values and concatenated into a 160-bit digest in big-endian order

## Standard documents

- FIPS PUB 180-4 (released in 2015, the latest version of the SHA-1 specification)
- Reference implementations can be found in the ifficial NIST examples and RFC 3174(an early description of SHA-1)

## Safety instructions

SHA-1 has been shown to be susceptible to collision attacks(such as the SHAttered attacks) and is no longer recommended for security-sensitive scenarios. NIST has deprecated it from uses such as digital signatures and recommends migrating to SHA-256 or SHA-3

# SHA-0

SHA-0 is the predecessor of SHA-1, released by NIST in 1993(FIPS PUB 180), and was replaced by SHA-1 in 1995. It's almost identical to SHA-1, except for one thing.

The only difference between SHA-0 and SHA-1 is:

In the step of expandnig 16 numbers into 80 numbers:

- SHA-0: Direct XOR, no circular left shift

```txt
W[t] = W[t-3] ⊕ W[t-8] ⊕ W[t-14] ⊕ W[t-16]
```

- SHA-1: After XOR, then rotate left by 1 bit

```txt
W[t] = ROTL1(W[t-3] ⊕ W[t-8] ⊕ W[t-14] ⊕ W[t-16])
```

There is just one more `ROTL1`, everything else is the same: the same 5 initial values, the same 80 rounds, the same 4-segment recipe, the same 20-byte output.

NIST did not publicly explain why, but later research found that: Without that circular left shift, SHA-0 is significantly less secure, and there are collision attacks that are mush easier than expected.

SHA-0 is completely unsafe. In 2004, Wang Xiaoyun and others preposed a SHA-0 collision attack, and later the attack cost continued to decrease.\
SHA-0 should not be used in practice, it is just a transitional version in the history cryptography.
