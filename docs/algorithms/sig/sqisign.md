# SQIsign

- **Algorithm type**: Digital signature scheme.
- **Main cryptographic assumption**: Hardness of computing the endomorphism ring of a supersingular elliptic curve (isogeny-based).
- **Principal submitters**: Marius A. Aardal, Gora Adj, Diego F. Aranha, Andrea Basso, Isaac Andrés Canales Martínez, Jorge Chávez-Saab, Maria Corte-Real Santos, Pierrick Dartois, Luca De Feo, Max Duparc, Jonathan Komada Eriksen, Tako Boris Fouotsa, Décio Luiz Gazzoni Filho, Basil Hess, David Kohel, Antonin Leroux, Patrick Longa, Luciano Maino, Michael Meyer, Kohei Nakagawa, Hiroshi Onuki, Lorenz Panny, Sikhar Patranabis, Christophe Petit, Giacomo Pope, Krijn Reijnders, Damien Robert, Francisco Rodríguez Henríquez, Sina Schaeffler, Benjamin Wesolowski.
- **Authors' website**: https://sqisign.org/
- **Specification version**: NIST Additional Digital Signatures Round 2.
- **Primary Source**<a name="primary-source"></a>:
  - **Source**: https://round2bin.local/sqisign/commit/7ef90063c483cb94dca898a762e74f94b8e4b7ed with copy_from_upstream patches
  - **Implementation license (SPDX-Identifier)**: Apache-2.0 AND LGPL-3.0-or-later AND (LGPL-3.0-or-later OR GPL-2.0-or-later) (SQIsign is Apache-2.0; the bundled DPE header is LGPL-3.0-or-later and the bundled mini-gmp is LGPL-3.0-or-later OR GPL-2.0-or-later)
- **Optimized Implementation sources**:
  - **broadwell**:<a name="broadwell"></a>
      - **Source**: https://round2bin.local/sqisign/commit/7ef90063c483cb94dca898a762e74f94b8e4b7ed with copy_from_upstream patches
      - **Implementation license (SPDX-Identifier)**: Apache-2.0 AND LGPL-3.0-or-later AND (LGPL-3.0-or-later OR GPL-2.0-or-later) (SQIsign is Apache-2.0; the bundled DPE header is LGPL-3.0-or-later and the bundled mini-gmp is LGPL-3.0-or-later OR GPL-2.0-or-later)


## Support

- **Upstream maintenance**: Best effort
- **OQS support tier**: Tier 3

## Parameter set summary

|  Parameter set  | Parameter set alias   | Security model   |   Claimed NIST Level |   Public key size (bytes) |   Secret key size (bytes) |   Signature size (bytes) |
|:---------------:|:----------------------|:-----------------|---------------------:|--------------------------:|--------------------------:|-------------------------:|
|  SQIsign-lvl1   | NA                    | EUF-CMA          |                    1 |                        65 |                       353 |                      148 |
|  SQIsign-lvl3   | NA                    | EUF-CMA          |                    3 |                        97 |                       529 |                      224 |
|  SQIsign-lvl5   | NA                    | EUF-CMA          |                    5 |                       129 |                       701 |                      292 |

## SQIsign-lvl1 implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?‡   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:----------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | True                  |
| [Primary Source](#primary-source) | broadwell                | x86\_64                     | Linux,Darwin                    | BMI2,ADX                | False                              | False                                          | True                  |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

 ‡For an explanation of what this denotes, consult the [Explanation of Terms](#explanation-of-terms) section at the end of this file.

## SQIsign-lvl3 implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | True                 |
| [Primary Source](#primary-source) | broadwell                | x86\_64                     | Linux,Darwin                    | BMI2,ADX                | False                              | False                                          | True                 |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## SQIsign-lvl5 implementation characteristics

|       Implementation source       | Identifier in upstream   | Supported architecture(s)   | Supported operating system(s)   | CPU extension(s) used   | No branching-on-secrets claimed?   | No branching-on-secrets checked by valgrind?   | Large stack usage?   |
|:---------------------------------:|:-------------------------|:----------------------------|:--------------------------------|:------------------------|:-----------------------------------|:-----------------------------------------------|:---------------------|
| [Primary Source](#primary-source) | ref                      | All                         | All                             | None                    | False                              | False                                          | True                 |
| [Primary Source](#primary-source) | broadwell                | x86\_64                     | Linux,Darwin                    | BMI2,ADX                | False                              | False                                          | True                 |

Are implementations chosen based on runtime CPU feature detection? **Yes**.

## Explanation of Terms

- **Large Stack Usage**: Implementations identified as having such may cause failures when running in threads or in constrained environments.