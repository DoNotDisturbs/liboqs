# SDitH

- **Algorithm type**: Digital signature scheme.
- **Main cryptographic assumption**: Hardness of the syndrome decoding problem (VOLE-in-the-head variant).
- **Principal submitters**: SDitH team (no author list is included in the NIST Round 3 package).
- **Authors' website**: https://sdith.org/
- **Specification version**: NIST Additional Digital Signatures Round 3.
- **Primary Source**<a name="primary-source"></a>:
  - **Source**: https://round3bin.local/sdith/commit/413dbdf3694bd98c86690f92f69fe1bec1db01ce with copy_from_upstream patches
  - **Implementation license (SPDX-Identifier)**: Unknown (no license file in the NIST Round 3 package)
- **Optimized Implementation sources**:
  - **avx2**:<a name="avx2"></a>
      - **Source**: https://round3bin.local/sdith/commit/413dbdf3694bd98c86690f92f69fe1bec1db01ce with copy_from_upstream patches
      - **Implementation license (SPDX-Identifier)**: Unknown (no license file in the NIST Round 3 package)


## Support

- **Upstream maintenance**: Best effort
- **OQS support tier**: Tier 3

## Parameter set summary

|       Parameter set        | Parameter set alias   | Security model   |   Claimed NIST Level |   Public key size (bytes) |   Secret key size (bytes) |   Signature size (bytes) |
|:--------------------------:|:----------------------|:-----------------|---------------------:|--------------------------:|--------------------------:|-------------------------:|
|      SDitH-CAT1-SHORT      | NA                    | EUF-CMA          |                    1 |                        70 |                       147 |                     3721 |
|      SDitH-CAT1-FAST       | NA                    | EUF-CMA          |                    1 |                        70 |                       147 |                     4914 |
|      SDitH-CAT3-SHORT      | NA                    | EUF-CMA          |                    3 |                        98 |                       208 |                     8484 |
|      SDitH-CAT3-FAST       | NA                    | EUF-CMA          |                    3 |                        98 |                       208 |                    10852 |
|      SDitH-CAT5-SHORT      | NA                    | EUF-CMA          |                    5 |                       132 |                       275 |                    15147 |
|      SDitH-CAT5-FAST       | NA                    | EUF-CMA          |                    5 |                       132 |                       275 |                    19144 |
| SDitH-CAT1-SHORT-CIPHERPOW | NA                    | EUF-CMA          |                    1 |                        70 |                       147 |                     3721 |
| SDitH-CAT1-FAST-CIPHERPOW  | NA                    | EUF-CMA          |                    1 |                        70 |                       147 |                     4643 |
| SDitH-CAT3-SHORT-CIPHERPOW | NA                    | EUF-CMA          |                    3 |                        98 |                       208 |                     8484 |
| SDitH-CAT3-FAST-CIPHERPOW  | NA                    | EUF-CMA          |                    3 |                        98 |                       208 |                    10452 |
| SDitH-CAT5-SHORT-CIPHERPOW | NA                    | EUF-CMA          |                    5 |                       132 |                       275 |                    15147 |
| SDitH-CAT5-FAST-CIPHERPOW  | NA                    | EUF-CMA          |                    5 |                       132 |                       275 |                    19144 |

## SDitH-CAT1-SHORT implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?‡   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:----------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                 |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                 |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

 ‡For an explanation of what this denotes, consult the [Explanation of Terms](#explanation-of-terms) section at the end of this file.

## SDitH-CAT1-FAST implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT3-SHORT implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT3-FAST implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT5-SHORT implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT5-FAST implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT1-SHORT-CIPHERPOW implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT1-FAST-CIPHERPOW implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT3-SHORT-CIPHERPOW implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT3-FAST-CIPHERPOW implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT5-SHORT-CIPHERPOW implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SDitH-CAT5-FAST-CIPHERPOW implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,PCLMULQDQ      | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## Explanation of Terms

- **Large Stack Usage**: Implementations identified as having such may cause failures when running in threads or in constrained environments.