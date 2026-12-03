# Round 3 Signature Sizes: liboqs vs. Official Specifications (`SPECS/`)

All **109 parameter sets** across all **8 NIST Round 3 additional signature families** match their official Round 3 specification PDFs under `SPECS/` **byte-for-byte** (109/109 exact matches, 0 mismatches).

Sources compared:
- **liboqs:** `src/sig/<family>/sig_<family>.h`, `docs/algorithms/sig/<family>.yml`, and runtime `OQS_SIG` struct values verified via `tools/test_sig/test_sig --all`.
- **Specifications:** The 8 PDFs under `SPECS/`.

## Summary by Family

| Family | Sets | PK / SK / Sig Match | Key Format Used in liboqs | Signature Length |
|---|---:|---|---|---|
| FAEST | 12 | 12/12 exact | Encoded `sk = x \|\| k` (Sec. 8.1) | Fixed |
| MAYO | 4 | 4/4 exact | Compact `cpk`, `csk` (NIST API) | Fixed |
| MQOM | 18 | 18/18 exact | Standard `sk = (pk, x)` | Fixed |
| QR-UOV | 30 | 30/30 exact | Compact `pk`, 32 B seed `sk` | Fixed |
| SDitH | 12 | 12/12 exact | Standard `pk = (seed_pk, y)`, `sk = (seed_pk, y, wit)` | Fixed |
| SNOVA | 18 | 18/18 exact | Seeded `sk` (96 B; only format in Round 3) | Fixed |
| SQIsign | 3 | 3/3 exact | Expanded `sk` (standard encoding) | Fixed |
| UOV | 12 | 12/12 exact | `classic` (`epk`,`esk`), `pkc` (`cpk`,`esk`), `pkc-skc` (`cpk`,`csk`) | Fixed |
| **Total** | **109** | **109/109 exact** | | |

---

## 1. FAEST (`FAEST_specifications.pdf` v3.0, Sept 1, 2026)

- **Spec citation:** PK & Sig from Sec. 3.1.1 Table 3.2 (p. 15) / Table 9.3 (p. 70); encoded SK (`x || k`, $N_{\text{st-bits}}/8 + \lambda/8$ B) from Sec. 8.1 (p. 64). Abstract SK `k` is $\lambda/8 \in \{16, 24, 32\}$ B.
- **Signature length:** Fixed (`BAVC.Open` zero-pads to exact target length).

| liboqs Name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Match |
|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `FAEST-128s` | 1 | 32 | 32 | 32 | 32 | 4,066 | 4,066 | Exact |
| `FAEST-128f` | 1 | 32 | 32 | 32 | 32 | 5,170 | 5,170 | Exact |
| `FAEST-192s` | 3 | 48 | 48 | 40 | 40 | 9,410 | 9,410 | Exact |
| `FAEST-192f` | 3 | 48 | 48 | 40 | 40 | 11,738 | 11,738 | Exact |
| `FAEST-256s` | 5 | 48 | 48 | 48 | 48 | 16,626 | 16,626 | Exact |
| `FAEST-256f` | 5 | 48 | 48 | 48 | 48 | 20,856 | 20,856 | Exact |
| `FAEST-EM-128s` | 1 | 32 | 32 | 32 | 32 | 3,466 | 3,466 | Exact |
| `FAEST-EM-128f` | 1 | 32 | 32 | 32 | 32 | 4,170 | 4,170 | Exact |
| `FAEST-EM-192s` | 3 | 48 | 48 | 48 | 48 | 7,874 | 7,874 | Exact |
| `FAEST-EM-192f` | 3 | 48 | 48 | 48 | 48 | 9,818 | 9,818 | Exact |
| `FAEST-EM-256s` | 5 | 64 | 64 | 64 | 64 | 14,554 | 14,554 | Exact |
| `FAEST-EM-256f` | 5 | 64 | 64 | 64 | 64 | 18,084 | 18,084 | Exact |

---

## 2. MAYO (`mayo_specification.pdf` Round 3)

- **Spec citation:** Sec. 2.1.7.1 Table 2.1 (p. 18 / PDF p. 19), Sec. 2.1.1 (pp. 6–7), Sec. 2.1.6 (p. 11).
- **Note:** NIST API (`MAYO.API.keypair`) outputs compact keys (`cpk`, `csk`). Spec also defines expanded keys `epk`/`esk` (153/152 KB, 117/115 KB, 371/368 KB, 828/823 KB). Round 3 updated `MAYO_1` and `MAYO_2` parameters.

| liboqs Name | Level | liboqs PK | Spec PK (`cpk`) | liboqs SK | Spec SK (`csk`) | liboqs Sig | Spec Sig | Match |
|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `MAYO-1` | 1 | 1,456 | 1,456 | 24 | 24 | 464 | 464 | Exact |
| `MAYO-2` | 1 | 2,928 | 2,928 | 24 | 24 | 239 | 239 | Exact |
| `MAYO-3` | 3 | 2,986 | 2,986 | 32 | 32 | 681 | 681 | Exact |
| `MAYO-5` | 5 | 5,554 | 5,554 | 40 | 40 | 964 | 964 | Exact |

---

## 3. MQOM (`MQOM_specifications.pdf` v3.0, Aug 31, 2026)

- **Spec citation:** Sec. 3.3 Table 9 (p. 45 / PDF p. 49); cross-checked with Table 19 (p. 65 / PDF p. 69).
- **Note:** Standard `sk = (pk, x)`. An optional discouraged seed-only `sk` ($2\lambda/8$ = 32/48/64 B) is noted in Sec. 3.2. All 18 Round 3 instances have fixed-length signatures.

| liboqs Name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Match |
|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `mqom3_cat1_gf2_shorter_ct` | 1 | 52 | 52 | 72 | 72 | 2,492 | 2,492 | Exact |
| `mqom3_cat1_gf2_shorter_ot` | 1 | 52 | 52 | 72 | 72 | 2,492 | 2,492 | Exact |
| `mqom3_cat1_gf16_short_ct` | 1 | 64 | 64 | 96 | 96 | 2,932 | 2,932 | Exact |
| `mqom3_cat1_gf16_short_ot` | 1 | 64 | 64 | 96 | 96 | 2,932 | 2,932 | Exact |
| `mqom3_cat1_gf16_fast_ct` | 1 | 64 | 64 | 96 | 96 | 3,316 | 3,316 | Exact |
| `mqom3_cat1_gf16_fast_ot` | 1 | 64 | 64 | 96 | 96 | 3,316 | 3,316 | Exact |
| `mqom3_cat3_gf2_shorter_ct` | 3 | 78 | 78 | 108 | 108 | 5,932 | 5,932 | Exact |
| `mqom3_cat3_gf2_shorter_ot` | 3 | 78 | 78 | 108 | 108 | 5,890 | 5,890 | Exact |
| `mqom3_cat3_gf16_short_ct` | 3 | 96 | 96 | 144 | 144 | 6,556 | 6,556 | Exact |
| `mqom3_cat3_gf16_short_ot` | 3 | 96 | 96 | 144 | 144 | 6,556 | 6,556 | Exact |
| `mqom3_cat3_gf16_fast_ct` | 3 | 96 | 96 | 144 | 144 | 7,564 | 7,564 | Exact |
| `mqom3_cat3_gf16_fast_ot` | 3 | 96 | 96 | 144 | 144 | 7,660 | 7,660 | Exact |
| `mqom3_cat5_gf2_shorter_ct` | 5 | 104 | 104 | 144 | 144 | 10,836 | 10,836 | Exact |
| `mqom3_cat5_gf2_shorter_ot` | 5 | 104 | 104 | 144 | 144 | 10,804 | 10,804 | Exact |
| `mqom3_cat5_gf16_short_ct` | 5 | 128 | 128 | 192 | 192 | 12,100 | 12,100 | Exact |
| `mqom3_cat5_gf16_short_ot` | 5 | 128 | 128 | 192 | 192 | 11,716 | 11,716 | Exact |
| `mqom3_cat5_gf16_fast_ct` | 5 | 128 | 128 | 192 | 192 | 13,540 | 13,540 | Exact |
| `mqom3_cat5_gf16_fast_ot` | 5 | 128 | 128 | 192 | 192 | 13,380 | 13,380 | Exact |

---

## 4. QR-UOV (`qruov_specifications.pdf` Round 3, Aug 31, 2026)

- **Spec citation:** Main $q=127$ sets in Sec. 4.5 Table 4 (p. 22); additional $q=7, 31$ sets in App. B Tables 16–17 (p. 68); optional expanded $q=127$ key sizes in App. C Table 19 (p. 71).
- **Note:** Each parameter tuple has both `aes` and `shake` variants (Sec. 4.8, p. 28) with identical PK, SK (32 B seed), and fixed Sig sizes — 15 tuples × 2 = 30 sets.

| liboqs Name (`aes` & `shake`) | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Match |
|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `qruov1q127l3v156m54{aes,shake}` | 1 | 24,256 | 24,256 | 32 | 32 | 200 | 200 | Exact |
| `qruov1q127l10v540m60{aes,shake}` | 1 | 11,041 | 11,041 | 32 | 32 | 541 | 541 | Exact |
| `qruov1q31l3v165m60{aes,shake}` | 1 | 23,641 | 23,641 | 32 | 32 | 157 | 157 | Exact |
| `qruov1q31l10v600m70{aes,shake}` | 1 | 12,266 | 12,266 | 32 | 32 | 435 | 435 | Exact |
| `qruov1q7l10v740m100{aes,shake}` | 1 | 20,641 | 20,641 | 32 | 32 | 331 | 331 | Exact |
| `qruov3q127l3v228m78{aes,shake}` | 3 | 71,884 | 71,884 | 32 | 32 | 292 | 292 | Exact |
| `qruov3q127l10v820m90{aes,shake}` | 3 | 35,454 | 35,454 | 32 | 32 | 821 | 821 | Exact |
| `qruov3q31l3v246m87{aes,shake}` | 3 | 70,976 | 70,976 | 32 | 32 | 233 | 233 | Exact |
| `qruov3q31l10v890m100{aes,shake}` | 3 | 34,391 | 34,391 | 32 | 32 | 643 | 643 | Exact |
| `qruov3q7l10v1100m140{aes,shake}` | 3 | 55,141 | 55,141 | 32 | 32 | 489 | 489 | Exact |
| `qruov5q127l3v306m105{aes,shake}` | 5 | 173,660 | 173,660 | 32 | 32 | 392 | 392 | Exact |
| `qruov5q127l10v1040m110{aes,shake}` | 5 | 63,541 | 63,541 | 32 | 32 | 1,039 | 1,039 | Exact |
| `qruov5q31l3v324m114{aes,shake}` | 5 | 158,405 | 158,405 | 32 | 32 | 306 | 306 | Exact |
| `qruov5q31l10v1120m120{aes,shake}` | 5 | 58,516 | 58,516 | 32 | 32 | 807 | 807 | Exact |
| `qruov5q7l10v1490m190{aes,shake}` | 5 | 135,391 | 135,391 | 32 | 32 | 662 | 662 | Exact |

---

## 5. SDitH (`SDitH_specifications.pdf` v3.0, Aug 31, 2026)

- **Spec citation:** Sec. 4.3 Table 4 (p. 40 / PDF p. 42) and Table 5 (p. 41 / PDF p. 43).
- **Note:** `BAVC.Open` zero-pads sibling paths to exact length, so signatures are fixed-length.

| liboqs Name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Match |
|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `SDitH-CAT1-SHORT` | 1 | 70 | 70 | 147 | 147 | 3,721 | 3,721 | Exact |
| `SDitH-CAT1-FAST` | 1 | 70 | 70 | 147 | 147 | 4,914 | 4,914 | Exact |
| `SDitH-CAT3-SHORT` | 3 | 98 | 98 | 208 | 208 | 8,484 | 8,484 | Exact |
| `SDitH-CAT3-FAST` | 3 | 98 | 98 | 208 | 208 | 10,852 | 10,852 | Exact |
| `SDitH-CAT5-SHORT` | 5 | 132 | 132 | 275 | 275 | 15,147 | 15,147 | Exact |
| `SDitH-CAT5-FAST` | 5 | 132 | 132 | 275 | 275 | 19,144 | 19,144 | Exact |
| `SDitH-CAT1-SHORT-CIPHERPOW` | 1 | 70 | 70 | 147 | 147 | 3,721 | 3,721 | Exact |
| `SDitH-CAT1-FAST-CIPHERPOW` | 1 | 70 | 70 | 147 | 147 | 4,643 | 4,643 | Exact |
| `SDitH-CAT3-SHORT-CIPHERPOW` | 3 | 98 | 98 | 208 | 208 | 8,484 | 8,484 | Exact |
| `SDitH-CAT3-FAST-CIPHERPOW` | 3 | 98 | 98 | 208 | 208 | 10,452 | 10,452 | Exact |
| `SDitH-CAT5-SHORT-CIPHERPOW` | 5 | 132 | 132 | 275 | 275 | 15,147 | 15,147 | Exact |
| `SDitH-CAT5-FAST-CIPHERPOW` | 5 | 132 | 132 | 275 | 275 | 19,144 | 19,144 | Exact |

---

## 6. SNOVA (`SNOVA_specifications.pdf` v3.0, Aug 2026)

- **Spec citation:** Sec. 1.9.1 Table 5 (p. 29) and Sec. 2.1 Tables 7–8 (pp. 31–32).
- **Note:** Round 3 removed expanded secret keys; only 96-byte seeded secret keys exist. SHAKE (default) and `_AES` variants have identical sizes (9 × 2 = 18 sets).

| liboqs Name (`SHAKE` & `_AES`) | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Match |
|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `SNOVA_I_K{,_AES}` | 1 | 376 | 376 | 96 | 96 | 528 | 528 | Exact |
| `SNOVA_I_B{,_AES}` | 1 | 656 | 656 | 96 | 96 | 388 | 388 | Exact |
| `SNOVA_I_S{,_AES}` | 1 | 1,016 | 1,016 | 96 | 96 | 272 | 272 | Exact |
| `SNOVA_III_K{,_AES}` | 3 | 912 | 912 | 96 | 96 | 688 | 688 | Exact |
| `SNOVA_III_B{,_AES}` | 3 | 1,416 | 1,416 | 96 | 96 | 532 | 532 | Exact |
| `SNOVA_III_S{,_AES}` | 3 | 2,032 | 2,032 | 96 | 96 | 456 | 456 | Exact |
| `SNOVA_V_K{,_AES}` | 5 | 1,216 | 1,216 | 96 | 96 | 896 | 896 | Exact |
| `SNOVA_V_B{,_AES}` | 5 | 1,891 | 1,891 | 96 | 96 | 691 | 691 | Exact |
| `SNOVA_V_S{,_AES}` | 5 | 2,716 | 2,716 | 96 | 96 | 591 | 591 | Exact |

---

## 7. SQIsign (`sqisign_specification.pdf` v3.0)

- **Spec citation:** Sec. 1.1 Table 1 (p. 4 / PDF p. 5), Ch. 6 Table 11 (p. 97 / PDF p. 98), Sec. 7.1 Table 12 (p. 99 / PDF p. 100).
- **Note:** All encodings are fixed-length; `sk` embeds `pk` plus the inert ideal and change-of-basis matrix.

| liboqs Name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Match |
|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `SQIsign-p324-3` (NIST-I) | 1 | 83 | 83 | 270 | 270 | 200 | 200 | Exact |
| `SQIsign-p500-27` (NIST-III) | 3 | 129 | 129 | 417 | 417 | 306 | 306 | Exact |
| `SQIsign-p664-17` (NIST-V) | 5 | 169 | 169 | 549 | 549 | 406 | 406 | Exact |

---

## 8. UOV (`UOV_Specification_R3.pdf` v3.0)

- **Spec citation:** Sec. 1 Table 1 (p. 5), Sec. 3.2.4 Table 3 (p. 17), Sec. 3.4 Table 4 (p. 21).
- **Note:** Round 3 updated `(n, m, q)` for `Ip`, `III`, and `V`. Signatures are fixed-length and interoperable across `classic`, `pkc`, and `pkc-skc`.

| liboqs Name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Match |
|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `OV-Is` (`classic`) | 1 | 412,160 | 412,160 | 348,704 | 348,704 | 96 | 96 | Exact |
| `OV-Ip` (`classic`) | 1 | 321,300 | 321,300 | 278,087 | 278,087 | 135 | 135 | Exact |
| `OV-III` (`classic`) | 3 | 1,347,912 | 1,347,912 | 1,167,440 | 1,167,440 | 209 | 209 | Exact |
| `OV-V` (`classic`) | 5 | 3,232,320 | 3,232,320 | 2,801,024 | 2,801,024 | 275 | 275 | Exact |
| `OV-Is-pkc` | 1 | 66,576 | 66,576 | 348,704 | 348,704 | 96 | 96 | Exact |
| `OV-Ip-pkc` | 1 | 46,591 | 46,591 | 278,087 | 278,087 | 135 | 135 | Exact |
| `OV-III-pkc` | 3 | 189,232 | 189,232 | 1,167,440 | 1,167,440 | 209 | 209 | Exact |
| `OV-V-pkc` | 5 | 446,992 | 446,992 | 2,801,024 | 2,801,024 | 275 | 275 | Exact |
| `OV-Is-pkc-skc` | 1 | 66,576 | 66,576 | 32 | 32 | 96 | 96 | Exact |
| `OV-Ip-pkc-skc` | 1 | 46,591 | 46,591 | 32 | 32 | 135 | 135 | Exact |
| `OV-III-pkc-skc` | 3 | 189,232 | 189,232 | 32 | 32 | 209 | 209 | Exact |
| `OV-V-pkc-skc` | 5 | 446,992 | 446,992 | 32 | 32 | 275 | 275 | Exact |
