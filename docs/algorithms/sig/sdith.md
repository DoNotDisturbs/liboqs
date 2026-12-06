# SDitH

- **Algorithm type**: Digital signature scheme.
- **Main cryptographic assumption**: Hardness of the syndrome decoding problem (VOLE-in-the-head variant).
- **Principal submitters**: Carlos Aguilar Melchor, Slim Bettaieb, Loïc Bidoux, Thibauld Feneuil, Philippe Gaborit, Nicolas Gama, Shay Gueron, James Howe, Andreas Hülsing, David Joseph, Antoine Joux, Mukul Kulkarni, Edoardo Persichetti, Tovohery H. Randrianarisoa, Matthieu Rivain, Dongze Yue.
- **Authors' website**: https://sdith.org/
- **Specification version**: NIST Additional Digital Signatures Round 2.
- **Primary Source**<a name="primary-source"></a>:
  - **Source**: https://round2bin.local/sdith/commit/9cfa7c885e8b22a52749fcc967d673066582ce2c with copy_from_upstream patches
  - **Implementation license (SPDX-Identifier)**: Unknown (no license file in the NIST Round 2 package)
- **Optimized Implementation sources**:
  - **avx2**:<a name="avx2"></a>
      - **Source**: https://round2bin.local/sdith/commit/9cfa7c885e8b22a52749fcc967d673066582ce2c with copy_from_upstream patches
      - **Implementation license (SPDX-Identifier)**: Unknown (no license file in the NIST Round 2 package)


## Support

- **Upstream maintenance**: Best effort
- **OQS support tier**: Tier 3

## Parameter set summary

|  Parameter set   | Parameter set alias   | Security model   |   Claimed NIST Level |   Public key size (bytes) |   Secret key size (bytes) |   Signature size (bytes) |
|:----------------:|:----------------------|:-----------------|---------------------:|--------------------------:|--------------------------:|-------------------------:|
| SDitH-CAT1-SHORT | NA                    | EUF-CMA          |                    1 |                        70 |                       163 |                     3705 |
| SDitH-CAT1-FAST  | NA                    | EUF-CMA          |                    1 |                        70 |                       163 |                     4484 |
| SDitH-CAT3-SHORT | NA                    | EUF-CMA          |                    3 |                        98 |                       232 |                     7964 |
| SDitH-CAT3-FAST  | NA                    | EUF-CMA          |                    3 |                        98 |                       232 |                     9916 |
| SDitH-CAT5-SHORT | NA                    | EUF-CMA          |                    5 |                       132 |                       307 |                    14121 |
| SDitH-CAT5-FAST  | NA                    | EUF-CMA          |                    5 |                       132 |                       307 |                    17540 |

## SDitH-CAT1-SHORT implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?‡   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:----------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                 |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux                           | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                 |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

 ‡For an explanation of what this denotes, consult the [Explanation of Terms](#explanation-of-terms) section at the end of this file.

## SDitH-CAT1-FAST implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux                           | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT3-SHORT implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux                           | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT3-FAST implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux                           | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT5-SHORT implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux                           | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT5-FAST implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux                           | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## Explanation of Terms

- **Large Stack Usage**: Implementations identified as having such may cause failures when running in threads or in constrained environments.