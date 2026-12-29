# FAEST

- **Algorithm type**: Digital signature scheme.
- **Main cryptographic assumption**: Security of AES (FAEST) / the Even-Mansour cipher (FAEST-EM) as one-way function, proven with VOLE-in-the-head.
- **Principal submitters**: Carsten Baum, Ward Beullens, Lennart Braun, Cyprien Delpech de Saint Guilhem, Michael Klooß, Christian Majenz, Shibam Mukherjee, Emmanuela Orsini, Sebastian Ramacher, Christian Rechberger, Lawrence Roy, Peter Scholl.
- **Authors' website**: https://faest.info/
- **Specification version**: NIST Additional Digital Signatures Round 3.
- **Primary Source**<a name="primary-source"></a>:
  - **Source**: https://round3bin.local/faest/commit/5223946fc78f86ef68840eb6ad5be56810848250 with copy_from_upstream patches
  - **Implementation license (SPDX-Identifier)**: MIT
- **Optimized Implementation sources**:
  - **avx2**:<a name="avx2"></a>
      - **Source**: https://round3bin.local/faest/commit/5223946fc78f86ef68840eb6ad5be56810848250 with copy_from_upstream patches
      - **Implementation license (SPDX-Identifier)**: MIT


## Support

- **Upstream maintenance**: Best effort
- **OQS support tier**: Tier 3

## Parameter set summary

|  Parameter set  | Parameter set alias   | Security model   |   Claimed NIST Level |   Public key size (bytes) |   Secret key size (bytes) |   Signature size (bytes) |
|:---------------:|:----------------------|:-----------------|---------------------:|--------------------------:|--------------------------:|-------------------------:|
|   FAEST-128s    | NA                    | EUF-CMA          |                    1 |                        32 |                        32 |                     4066 |
|   FAEST-128f    | NA                    | EUF-CMA          |                    1 |                        32 |                        32 |                     5170 |
|   FAEST-192s    | NA                    | EUF-CMA          |                    3 |                        48 |                        40 |                     9410 |
|   FAEST-192f    | NA                    | EUF-CMA          |                    3 |                        48 |                        40 |                    11738 |
|   FAEST-256s    | NA                    | EUF-CMA          |                    5 |                        48 |                        48 |                    16626 |
|   FAEST-256f    | NA                    | EUF-CMA          |                    5 |                        48 |                        48 |                    20856 |
|  FAEST-EM-128s  | NA                    | EUF-CMA          |                    1 |                        32 |                        32 |                     3466 |
|  FAEST-EM-128f  | NA                    | EUF-CMA          |                    1 |                        32 |                        32 |                     4170 |
|  FAEST-EM-192s  | NA                    | EUF-CMA          |                    3 |                        48 |                        48 |                     7874 |
|  FAEST-EM-192f  | NA                    | EUF-CMA          |                    3 |                        48 |                        48 |                     9818 |
|  FAEST-EM-256s  | NA                    | EUF-CMA          |                    5 |                        64 |                        64 |                    14554 |
|  FAEST-EM-256f  | NA                    | EUF-CMA          |                    5 |                        64 |                        64 |                    18084 |

## FAEST-128s implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?‡   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:----------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                 |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                 |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

 ‡For an explanation of what this denotes, consult the [Explanation of Terms](#explanation-of-terms) section at the end of this file.

## FAEST-128f implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## FAEST-192s implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## FAEST-192f implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## FAEST-256s implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## FAEST-256f implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## FAEST-EM-128s implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## FAEST-EM-128f implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## FAEST-EM-192s implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## FAEST-EM-192f implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## FAEST-EM-256s implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## FAEST-EM-256f implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used        | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:-----------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                         | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AES,AVX2,BMI1,BMI2,PCLMULQDQ | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## Explanation of Terms

- **Large Stack Usage**: Implementations identified as having such may cause failures when running in threads or in constrained environments.