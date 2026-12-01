# QR-UOV

- **Algorithm type**: Digital signature scheme.
- **Main cryptographic assumption**: Hardness of the quotient-ring unbalanced oil and vinegar (QR-UOV) problem.
- **Principal submitters**: QR-UOV team (no author list is included in the NIST Round 3 package).
- **Authors' website**: None
- **Specification version**: NIST Additional Digital Signatures Round 3.
- **Primary Source**<a name="primary-source"></a>:
  - **Source**: https://round3bin.local/qruov/commit/82033f2a4b197b064c42cb36fe746689d14f07ca with copy_from_upstream patches
  - **Implementation license (SPDX-Identifier)**: 0BSD
- **Optimized Implementation sources**:
  - **ref**:<a name="ref"></a>
      - **Source**: https://round3bin.local/qruov/commit/82033f2a4b197b064c42cb36fe746689d14f07ca with copy_from_upstream patches
      - **Implementation license (SPDX-Identifier)**: 0BSD
  - **avx2**:<a name="avx2"></a>
      - **Source**: https://round3bin.local/qruov/commit/82033f2a4b197b064c42cb36fe746689d14f07ca with copy_from_upstream patches
      - **Implementation license (SPDX-Identifier)**: 0BSD


## Support

- **Upstream maintenance**: Best effort
- **OQS support tier**: Tier 3

## Parameter set summary

|        Parameter set        | Parameter set alias   | Security model   |   Claimed NIST Level |   Public key size (bytes) |   Secret key size (bytes) |   Signature size (bytes) |
|:---------------------------:|:----------------------|:-----------------|---------------------:|--------------------------:|--------------------------:|-------------------------:|
|   qruov1q127l3v156m54aes    | NA                    | EUF-CMA          |                    1 |                     24256 |                        32 |                      200 |
|  qruov1q127l3v156m54shake   | NA                    | EUF-CMA          |                    1 |                     24256 |                        32 |                      200 |
|   qruov1q127l10v540m60aes   | NA                    | EUF-CMA          |                    1 |                     11041 |                        32 |                      541 |
|  qruov1q127l10v540m60shake  | NA                    | EUF-CMA          |                    1 |                     11041 |                        32 |                      541 |
|    qruov1q31l3v165m60aes    | NA                    | EUF-CMA          |                    1 |                     23641 |                        32 |                      157 |
|   qruov1q31l3v165m60shake   | NA                    | EUF-CMA          |                    1 |                     23641 |                        32 |                      157 |
|   qruov1q31l10v600m70aes    | NA                    | EUF-CMA          |                    1 |                     12266 |                        32 |                      435 |
|  qruov1q31l10v600m70shake   | NA                    | EUF-CMA          |                    1 |                     12266 |                        32 |                      435 |
|   qruov1q7l10v740m100aes    | NA                    | EUF-CMA          |                    1 |                     20641 |                        32 |                      331 |
|  qruov1q7l10v740m100shake   | NA                    | EUF-CMA          |                    1 |                     20641 |                        32 |                      331 |
|   qruov3q127l3v228m78aes    | NA                    | EUF-CMA          |                    3 |                     71884 |                        32 |                      292 |
|  qruov3q127l3v228m78shake   | NA                    | EUF-CMA          |                    3 |                     71884 |                        32 |                      292 |
|   qruov3q127l10v820m90aes   | NA                    | EUF-CMA          |                    3 |                     35454 |                        32 |                      821 |
|  qruov3q127l10v820m90shake  | NA                    | EUF-CMA          |                    3 |                     35454 |                        32 |                      821 |
|    qruov3q31l3v246m87aes    | NA                    | EUF-CMA          |                    3 |                     70976 |                        32 |                      233 |
|   qruov3q31l3v246m87shake   | NA                    | EUF-CMA          |                    3 |                     70976 |                        32 |                      233 |
|   qruov3q31l10v890m100aes   | NA                    | EUF-CMA          |                    3 |                     34391 |                        32 |                      643 |
|  qruov3q31l10v890m100shake  | NA                    | EUF-CMA          |                    3 |                     34391 |                        32 |                      643 |
|   qruov3q7l10v1100m140aes   | NA                    | EUF-CMA          |                    3 |                     55141 |                        32 |                      489 |
|  qruov3q7l10v1100m140shake  | NA                    | EUF-CMA          |                    3 |                     55141 |                        32 |                      489 |
|   qruov5q127l3v306m105aes   | NA                    | EUF-CMA          |                    5 |                    173660 |                        32 |                      392 |
|  qruov5q127l3v306m105shake  | NA                    | EUF-CMA          |                    5 |                    173660 |                        32 |                      392 |
|  qruov5q127l10v1040m110aes  | NA                    | EUF-CMA          |                    5 |                     63541 |                        32 |                     1039 |
| qruov5q127l10v1040m110shake | NA                    | EUF-CMA          |                    5 |                     63541 |                        32 |                     1039 |
|   qruov5q31l3v324m114aes    | NA                    | EUF-CMA          |                    5 |                    158405 |                        32 |                      306 |
|  qruov5q31l3v324m114shake   | NA                    | EUF-CMA          |                    5 |                    158405 |                        32 |                      306 |
|  qruov5q31l10v1120m120aes   | NA                    | EUF-CMA          |                    5 |                     58516 |                        32 |                      807 |
| qruov5q31l10v1120m120shake  | NA                    | EUF-CMA          |                    5 |                     58516 |                        32 |                      807 |
|   qruov5q7l10v1490m190aes   | NA                    | EUF-CMA          |                    5 |                    135391 |                        32 |                      662 |
|  qruov5q7l10v1490m190shake  | NA                    | EUF-CMA          |                    5 |                    135391 |                        32 |                      662 |

## qruov1q127l3v156m54aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?‡   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:----------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                 |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                 |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                 |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

 ‡For an explanation of what this denotes, consult the [Explanation of Terms](#explanation-of-terms) section at the end of this file.

## qruov1q127l3v156m54shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov1q127l10v540m60aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov1q127l10v540m60shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov1q31l3v165m60aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov1q31l3v165m60shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov1q31l10v600m70aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov1q31l10v600m70shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov1q7l10v740m100aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov1q7l10v740m100shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov3q127l3v228m78aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov3q127l3v228m78shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov3q127l10v820m90aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov3q127l10v820m90shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov3q31l3v246m87aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov3q31l3v246m87shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov3q31l10v890m100aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov3q31l10v890m100shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov3q7l10v1100m140aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov3q7l10v1100m140shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov5q127l3v306m105aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov5q127l3v306m105shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov5q127l10v1040m110aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov5q127l10v1040m110shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov5q31l3v324m114aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov5q31l3v324m114shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov5q31l10v1120m120aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov5q31l10v1120m120shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov5q7l10v1490m190aes implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## qruov5q7l10v1490m190shake implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | opt                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | False                |
| [Primary Source](#primary-source) | avx2                     | x86\_64                     | Linux,Darwin                    | AVX2,BMI2,AES           | False                              | False                                          | False                |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## Explanation of Terms

- **Large Stack Usage**: Implementations identified as having such may cause failures when running in threads or in constrained environments.