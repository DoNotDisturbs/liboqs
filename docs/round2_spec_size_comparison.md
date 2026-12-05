# Round 2 signature sizes: liboqs vs. the Round 2 specifications

All **141 parameter sets** of the 8 NIST additional-signature Round 2 families integrated in this branch were compared with the key and signature sizes in their Round 2 specification documents. **There are no mismatches.** The only differences are rounding: the spec prints a fractional or truncated byte count and the authors' code rounds up (SNOVA, QR-UOV; details below).

Sources:

- **liboqs:** `OQS_SIG_<alg>_length_*` in the generated `src/sig/<family>/sig_<family>.h` (the same values are in `docs/algorithms/sig/<family>.yml` and are reported at run time by `tools/test_sig`).
- **Specifications:** the Round 2 specification PDFs in `src/round2bin/_SPEC-DOCS/`. The FAEST, MQOM and SDitH PDFs there are byte-identical to the ones shipped in their submission packages.
- **Implementations:** every size also matches the authors' `api.h` and the record lengths of their `.rsp` KAT files, which liboqs reproduces byte-for-byte.

## Summary

| Family | Instances | Exact | Rounding only | Mismatch |
|---|---:|---:|---:|---:|
| FAEST | 12 | 12 | 0 | 0 |
| MAYO | 4 | 4 | 0 | 0 |
| MQOM | 36 | 36 | 0 | 0 |
| QR-UOV | 24 | 18 | 6 | 0 |
| SDitH | 6 | 6 | 0 | 0 |
| SNOVA | 44 | 24 | 20 | 0 |
| SQIsign | 3 | 3 | 0 | 0 |
| UOV | 12 | 12 | 0 | 0 |
| **Total** | **141** | **115** | **26** | **0** |

---

## 1. FAEST

- **Spec:** `faest-spec-v2.0.pdf` (FAEST v2.0), Table 8.1 (sizes columns: sk, pk, signature).
- **Note:** Fixed-length signatures. The `ref` and `avx2` implementations produce identical KATs.

| liboqs name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Result |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `FAEST-128s` | 1 | 32 | 32 | 32 | 32 | 4,506 | 4,506 | Exact |
| `FAEST-128f` | 1 | 32 | 32 | 32 | 32 | 5,924 | 5,924 | Exact |
| `FAEST-192s` | 3 | 48 | 48 | 40 | 40 | 11,260 | 11,260 | Exact |
| `FAEST-192f` | 3 | 48 | 48 | 40 | 40 | 14,948 | 14,948 | Exact |
| `FAEST-256s` | 5 | 48 | 48 | 48 | 48 | 20,696 | 20,696 | Exact |
| `FAEST-256f` | 5 | 48 | 48 | 48 | 48 | 26,548 | 26,548 | Exact |
| `FAEST-EM-128s` | 1 | 32 | 32 | 32 | 32 | 3,906 | 3,906 | Exact |
| `FAEST-EM-128f` | 1 | 32 | 32 | 32 | 32 | 5,060 | 5,060 | Exact |
| `FAEST-EM-192s` | 3 | 48 | 48 | 48 | 48 | 9,340 | 9,340 | Exact |
| `FAEST-EM-192f` | 3 | 48 | 48 | 48 | 48 | 12,380 | 12,380 | Exact |
| `FAEST-EM-256s` | 5 | 64 | 64 | 64 | 64 | 17,984 | 17,984 | Exact |
| `FAEST-EM-256f` | 5 | 64 | 64 | 64 | 64 | 23,476 | 23,476 | Exact |

---

## 2. MAYO

- **Spec:** `mayo-round2.pdf`, Sec. 2.1.7.1 Table 2.1.
- **Note:** The NIST API uses compact keys (`cpk`, `csk`). Table 2.2 ("Additional parameter sets") lists about 30 further (n, m, o, k) choices "to showcase the possible trade-offs"; the authors provide no implementation or KATs for them (MAYO-C only builds MAYO_1/2/3/5), so they are not integrated (see Exclusions).

| liboqs name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Result |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `MAYO-1` | 1 | 1,420 | 1,420 | 24 | 24 | 454 | 454 | Exact |
| `MAYO-2` | 1 | 4,912 | 4,912 | 24 | 24 | 186 | 186 | Exact |
| `MAYO-3` | 3 | 2,986 | 2,986 | 32 | 32 | 681 | 681 | Exact |
| `MAYO-5` | 5 | 5,554 | 5,554 | 40 | 40 | 964 | 964 | Exact |

---

## 3. MQOM

- **Spec:** `mqom-v2.1.pdf`, Sec. 3.3 Table 7 (signature size given as 3-round / 5-round).
- **Note:** All 18 parameter sets x {3-round, 5-round} = 36 instances. Table 19 (VOLEitH-style variant) is only a comparison, not a proposed instance.

| liboqs name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Result |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `mqom2_cat1_gf2_fast_r3` | 1 | 52 | 52 | 72 | 72 | 3,212 | 3,212 | Exact |
| `mqom2_cat1_gf2_fast_r5` | 1 | 52 | 52 | 72 | 72 | 3,144 | 3,144 | Exact |
| `mqom2_cat1_gf2_short_r3` | 1 | 52 | 52 | 72 | 72 | 2,868 | 2,868 | Exact |
| `mqom2_cat1_gf2_short_r5` | 1 | 52 | 52 | 72 | 72 | 2,820 | 2,820 | Exact |
| `mqom2_cat1_gf16_fast_r3` | 1 | 60 | 60 | 88 | 88 | 3,484 | 3,484 | Exact |
| `mqom2_cat1_gf16_fast_r5` | 1 | 60 | 60 | 88 | 88 | 3,280 | 3,280 | Exact |
| `mqom2_cat1_gf16_short_r3` | 1 | 60 | 60 | 88 | 88 | 3,060 | 3,060 | Exact |
| `mqom2_cat1_gf16_short_r5` | 1 | 60 | 60 | 88 | 88 | 2,916 | 2,916 | Exact |
| `mqom2_cat1_gf256_fast_r3` | 1 | 80 | 80 | 128 | 128 | 4,164 | 4,164 | Exact |
| `mqom2_cat1_gf256_fast_r5` | 1 | 80 | 80 | 128 | 128 | 3,620 | 3,620 | Exact |
| `mqom2_cat1_gf256_short_r3` | 1 | 80 | 80 | 128 | 128 | 3,540 | 3,540 | Exact |
| `mqom2_cat1_gf256_short_r5` | 1 | 80 | 80 | 128 | 128 | 3,156 | 3,156 | Exact |
| `mqom2_cat3_gf2_fast_r3` | 3 | 78 | 78 | 108 | 108 | 7,576 | 7,576 | Exact |
| `mqom2_cat3_gf2_fast_r5` | 3 | 78 | 78 | 108 | 108 | 7,414 | 7,414 | Exact |
| `mqom2_cat3_gf2_short_r3` | 3 | 78 | 78 | 108 | 108 | 6,388 | 6,388 | Exact |
| `mqom2_cat3_gf2_short_r5` | 3 | 78 | 78 | 108 | 108 | 6,280 | 6,280 | Exact |
| `mqom2_cat3_gf16_fast_r3` | 3 | 90 | 90 | 132 | 132 | 8,224 | 8,224 | Exact |
| `mqom2_cat3_gf16_fast_r5` | 3 | 90 | 90 | 132 | 132 | 7,738 | 7,738 | Exact |
| `mqom2_cat3_gf16_short_r3` | 3 | 90 | 90 | 132 | 132 | 6,820 | 6,820 | Exact |
| `mqom2_cat3_gf16_short_r5` | 3 | 90 | 90 | 132 | 132 | 6,496 | 6,496 | Exact |
| `mqom2_cat3_gf256_fast_r3` | 3 | 120 | 120 | 192 | 192 | 9,844 | 9,844 | Exact |
| `mqom2_cat3_gf256_fast_r5` | 3 | 120 | 120 | 192 | 192 | 8,548 | 8,548 | Exact |
| `mqom2_cat3_gf256_short_r3` | 3 | 120 | 120 | 192 | 192 | 7,900 | 7,900 | Exact |
| `mqom2_cat3_gf256_short_r5` | 3 | 120 | 120 | 192 | 192 | 7,036 | 7,036 | Exact |
| `mqom2_cat5_gf2_fast_r3` | 5 | 104 | 104 | 144 | 144 | 13,412 | 13,412 | Exact |
| `mqom2_cat5_gf2_fast_r5` | 5 | 104 | 104 | 144 | 144 | 13,124 | 13,124 | Exact |
| `mqom2_cat5_gf2_short_r3` | 5 | 104 | 104 | 144 | 144 | 11,764 | 11,764 | Exact |
| `mqom2_cat5_gf2_short_r5` | 5 | 104 | 104 | 144 | 144 | 11,564 | 11,564 | Exact |
| `mqom2_cat5_gf16_fast_r3` | 5 | 122 | 122 | 180 | 180 | 14,708 | 14,708 | Exact |
| `mqom2_cat5_gf16_fast_r5` | 5 | 122 | 122 | 180 | 180 | 13,772 | 13,772 | Exact |
| `mqom2_cat5_gf16_short_r3` | 5 | 122 | 122 | 180 | 180 | 12,664 | 12,664 | Exact |
| `mqom2_cat5_gf16_short_r5` | 5 | 122 | 122 | 180 | 180 | 12,014 | 12,014 | Exact |
| `mqom2_cat5_gf256_fast_r3` | 5 | 160 | 160 | 256 | 256 | 17,444 | 17,444 | Exact |
| `mqom2_cat5_gf256_fast_r5` | 5 | 160 | 160 | 256 | 256 | 15,140 | 15,140 | Exact |
| `mqom2_cat5_gf256_short_r3` | 5 | 160 | 160 | 256 | 256 | 14,564 | 14,564 | Exact |
| `mqom2_cat5_gf256_short_r5` | 5 | 160 | 160 | 256 | 256 | 12,964 | 12,964 | Exact |

---

## 4. QR-UOV

- **Spec:** `qruov_Spec-v2.0.pdf`, Table 5. The AES and SHAKE PRG variants have identical sizes.
- **Note:** For (q, v, m, l) = (127, 156, 54, 3), (127, 228, 78, 3) and (31, 246, 87, 3) the spec prints the public key, and for (31, 246, 87, 3) also the signature, one byte smaller than the implementation: these sizes are not whole bytes (e.g. pk = 24,255.25 B) and the spec truncates them, while the authors' code rounds up with `BITS2BYTES`. The `.rsp` files generated with the authors' own build confirm the implementation values (e.g. (31, 246, 87, 3): pk 70,984 B, smlen = mlen + 233). The check computes each exact size from the spec formula and accepts only spec = floor and liboqs = ceil. liboqs keeps the implementation values.

| liboqs name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Result |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `qruov1q7l10v740m100aes` | 1 | 20,641 | 20,641 | 32 | 32 | 331 | 331 | Exact |
| `qruov1q7l10v740m100shake` | 1 | 20,641 | 20,641 | 32 | 32 | 331 | 331 | Exact |
| `qruov1q31l3v165m60aes` | 1 | 23,641 | 23,641 | 32 | 32 | 157 | 157 | Exact |
| `qruov1q31l3v165m60shake` | 1 | 23,641 | 23,641 | 32 | 32 | 157 | 157 | Exact |
| `qruov1q31l10v600m70aes` | 1 | 12,266 | 12,266 | 32 | 32 | 435 | 435 | Exact |
| `qruov1q31l10v600m70shake` | 1 | 12,266 | 12,266 | 32 | 32 | 435 | 435 | Exact |
| `qruov1q127l3v156m54aes` | 1 | 24,256 | 24,255 | 32 | 32 | 200 | 200 | spec truncated, +1 B (see note) |
| `qruov1q127l3v156m54shake` | 1 | 24,256 | 24,255 | 32 | 32 | 200 | 200 | spec truncated, +1 B (see note) |
| `qruov3q7l10v1100m140aes` | 3 | 55,149 | 55,149 | 48 | 48 | 489 | 489 | Exact |
| `qruov3q7l10v1100m140shake` | 3 | 55,149 | 55,149 | 48 | 48 | 489 | 489 | Exact |
| `qruov3q31l3v246m87aes` | 3 | 70,984 | 70,983 | 48 | 48 | 233 | 232 | spec truncated, +1 B (see note) |
| `qruov3q31l3v246m87shake` | 3 | 70,984 | 70,983 | 48 | 48 | 233 | 232 | spec truncated, +1 B (see note) |
| `qruov3q31l10v890m100aes` | 3 | 34,399 | 34,399 | 48 | 48 | 643 | 643 | Exact |
| `qruov3q31l10v890m100shake` | 3 | 34,399 | 34,399 | 48 | 48 | 643 | 643 | Exact |
| `qruov3q127l3v228m78aes` | 3 | 71,892 | 71,891 | 48 | 48 | 292 | 292 | spec truncated, +1 B (see note) |
| `qruov3q127l3v228m78shake` | 3 | 71,892 | 71,891 | 48 | 48 | 292 | 292 | spec truncated, +1 B (see note) |
| `qruov5q7l10v1490m190aes` | 5 | 135,407 | 135,407 | 64 | 64 | 662 | 662 | Exact |
| `qruov5q7l10v1490m190shake` | 5 | 135,407 | 135,407 | 64 | 64 | 662 | 662 | Exact |
| `qruov5q31l3v324m114aes` | 5 | 158,421 | 158,421 | 64 | 64 | 306 | 306 | Exact |
| `qruov5q31l3v324m114shake` | 5 | 158,421 | 158,421 | 64 | 64 | 306 | 306 | Exact |
| `qruov5q31l10v1120m120aes` | 5 | 58,532 | 58,532 | 64 | 64 | 807 | 807 | Exact |
| `qruov5q31l10v1120m120shake` | 5 | 58,532 | 58,532 | 64 | 64 | 807 | 807 | Exact |
| `qruov5q127l3v306m105aes` | 5 | 173,676 | 173,676 | 64 | 64 | 392 | 392 | Exact |
| `qruov5q127l3v306m105shake` | 5 | 173,676 | 173,676 | 64 | 64 | 392 | 392 | Exact |

---

## 5. SDitH

- **Spec:** `sdith-v2.0.pdf`, Sec. 4.3 Table 4 (average signature size = maximum).
- **Note:** Section 6 variants (F256 instances, TCitH-based proof system) are presented as possible future variants with no implementation; not integrated.

| liboqs name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Result |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `SDitH-CAT1-SHORT` | 1 | 70 | 70 | 163 | 163 | 3,705 | 3,705 | Exact |
| `SDitH-CAT1-FAST` | 1 | 70 | 70 | 163 | 163 | 4,484 | 4,484 | Exact |
| `SDitH-CAT3-SHORT` | 3 | 98 | 98 | 232 | 232 | 7,964 | 7,964 | Exact |
| `SDitH-CAT3-FAST` | 3 | 98 | 98 | 232 | 232 | 9,916 | 9,916 | Exact |
| `SDitH-CAT5-SHORT` | 5 | 132 | 132 | 307 | 307 | 14,121 | 14,121 | Exact |
| `SDitH-CAT5-FAST` | 5 | 132 | 132 | 307 | 307 | 17,540 | 17,540 | Exact |

---

## 6. SNOVA

- **Spec:** `snova-spec-round2-web.pdf`, Table 6 (pk, sig, esk/ssk). Each (v, o, l) set exists with the AES and SHAKE PRNG and with the seed (`ssk`, 48 B) or expanded (`_esk`) secret key: 11 x 2 x 2 = 44 instances.
- **Note:** The spec prints some sizes as half bytes (4-bit packing, e.g. 164.5); the implementation rounds up to whole bytes. liboqs 0.16.0 only shipped a subset of SNOVA; all 44 are now available.

| liboqs name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Result |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `SNOVA_24_5_4` | 1 | 1,016 | 1,016 | 48 | 48 | 248 | 248 | Exact |
| `SNOVA_24_5_4_SHAKE` | 1 | 1,016 | 1,016 | 48 | 48 | 248 | 248 | Exact |
| `SNOVA_24_5_4_esk` | 1 | 1,016 | 1,016 | 36,848 | 36,848 | 248 | 248 | Exact |
| `SNOVA_24_5_4_SHAKE_esk` | 1 | 1,016 | 1,016 | 36,848 | 36,848 | 248 | 248 | Exact |
| `SNOVA_37_17_2` | 1 | 9,842 | 9,842 | 48 | 48 | 124 | 124 | Exact |
| `SNOVA_37_17_2_SHAKE` | 1 | 9,842 | 9,842 | 48 | 48 | 124 | 124 | Exact |
| `SNOVA_37_17_2_esk` | 1 | 9,842 | 9,842 | 91,440 | 91,440 | 124 | 124 | Exact |
| `SNOVA_37_17_2_SHAKE_esk` | 1 | 9,842 | 9,842 | 91,440 | 91,440 | 124 | 124 | Exact |
| `SNOVA_25_8_3` | 1 | 2,320 | 2,320 | 48 | 48 | 165 | 164.5 | spec value rounded up |
| `SNOVA_25_8_3_SHAKE` | 1 | 2,320 | 2,320 | 48 | 48 | 165 | 164.5 | spec value rounded up |
| `SNOVA_25_8_3_esk` | 1 | 2,320 | 2,320 | 39,576 | 39,576 | 165 | 164.5 | spec value rounded up |
| `SNOVA_25_8_3_SHAKE_esk` | 1 | 2,320 | 2,320 | 39,576 | 39,576 | 165 | 164.5 | spec value rounded up |
| `SNOVA_56_25_2` | 3 | 31,266 | 31,266 | 48 | 48 | 178 | 178 | Exact |
| `SNOVA_56_25_2_SHAKE` | 3 | 31,266 | 31,266 | 48 | 48 | 178 | 178 | Exact |
| `SNOVA_56_25_2_esk` | 3 | 31,266 | 31,266 | 300,848 | 300,848 | 178 | 178 | Exact |
| `SNOVA_56_25_2_SHAKE_esk` | 3 | 31,266 | 31,266 | 300,848 | 300,848 | 178 | 178 | Exact |
| `SNOVA_49_11_3` | 3 | 6,006 | 6,005.5 | 48 | 48 | 286 | 286 | spec value rounded up |
| `SNOVA_49_11_3_SHAKE` | 3 | 6,006 | 6,005.5 | 48 | 48 | 286 | 286 | spec value rounded up |
| `SNOVA_49_11_3_esk` | 3 | 6,006 | 6,005.5 | 177,060 | 177,060 | 286 | 286 | spec value rounded up |
| `SNOVA_49_11_3_SHAKE_esk` | 3 | 6,006 | 6,005.5 | 177,060 | 177,060 | 286 | 286 | spec value rounded up |
| `SNOVA_37_8_4` | 3 | 4,112 | 4,112 | 48 | 48 | 376 | 376 | Exact |
| `SNOVA_37_8_4_SHAKE` | 3 | 4,112 | 4,112 | 48 | 48 | 376 | 376 | Exact |
| `SNOVA_37_8_4_esk` | 3 | 4,112 | 4,112 | 133,040 | 133,040 | 376 | 376 | Exact |
| `SNOVA_37_8_4_SHAKE_esk` | 3 | 4,112 | 4,112 | 133,040 | 133,040 | 376 | 376 | Exact |
| `SNOVA_24_5_5` | 3 | 1,579 | 1,578.5 | 48 | 48 | 379 | 378.5 | spec value rounded up |
| `SNOVA_24_5_5_SHAKE` | 3 | 1,579 | 1,578.5 | 48 | 48 | 379 | 378.5 | spec value rounded up |
| `SNOVA_24_5_5_esk` | 3 | 1,579 | 1,578.5 | 60,048 | 60,048 | 379 | 378.5 | spec value rounded up |
| `SNOVA_24_5_5_SHAKE_esk` | 3 | 1,579 | 1,578.5 | 60,048 | 60,048 | 379 | 378.5 | spec value rounded up |
| `SNOVA_75_33_2` | 5 | 71,890 | 71,890 | 48 | 48 | 232 | 232 | Exact |
| `SNOVA_75_33_2_SHAKE` | 5 | 71,890 | 71,890 | 48 | 48 | 232 | 232 | Exact |
| `SNOVA_75_33_2_esk` | 5 | 71,890 | 71,890 | 704,532 | 704,532 | 232 | 232 | Exact |
| `SNOVA_75_33_2_SHAKE_esk` | 5 | 71,890 | 71,890 | 704,532 | 704,532 | 232 | 232 | Exact |
| `SNOVA_66_15_3` | 5 | 15,204 | 15,203.5 | 48 | 48 | 381 | 380.5 | spec value rounded up |
| `SNOVA_66_15_3_SHAKE` | 5 | 15,204 | 15,203.5 | 48 | 48 | 381 | 380.5 | spec value rounded up |
| `SNOVA_66_15_3_esk` | 5 | 15,204 | 15,203.5 | 435,423 | 435,423 | 381 | 380.5 | spec value rounded up |
| `SNOVA_66_15_3_SHAKE_esk` | 5 | 15,204 | 15,203.5 | 435,423 | 435,423 | 381 | 380.5 | spec value rounded up |
| `SNOVA_60_10_4` | 5 | 8,016 | 8,016 | 48 | 48 | 576 | 576 | Exact |
| `SNOVA_60_10_4_SHAKE` | 5 | 8,016 | 8,016 | 48 | 48 | 576 | 576 | Exact |
| `SNOVA_60_10_4_esk` | 5 | 8,016 | 8,016 | 395,248 | 395,248 | 576 | 576 | Exact |
| `SNOVA_60_10_4_SHAKE_esk` | 5 | 8,016 | 8,016 | 395,248 | 395,248 | 576 | 576 | Exact |
| `SNOVA_29_6_5` | 5 | 2,716 | 2,716 | 48 | 48 | 454 | 453.5 | spec value rounded up |
| `SNOVA_29_6_5_SHAKE` | 5 | 2,716 | 2,716 | 48 | 48 | 454 | 453.5 | spec value rounded up |
| `SNOVA_29_6_5_esk` | 5 | 2,716 | 2,716 | 100,398 | 100,398 | 454 | 453.5 | spec value rounded up |
| `SNOVA_29_6_5_SHAKE_esk` | 5 | 2,716 | 2,716 | 100,398 | 100,398 | 454 | 453.5 | spec value rounded up |

---

## 7. SQIsign

- **Spec:** `sqisign-20250707.pdf` (SQIsign v2.0.1), Table 1 / Table 4.
- **Note:** Fixed-length signatures.

| liboqs name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Result |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `SQIsign-lvl1` | 1 | 65 | 65 | 353 | 353 | 148 | 148 | Exact |
| `SQIsign-lvl3` | 3 | 97 | 97 | 529 | 529 | 224 | 224 | Exact |
| `SQIsign-lvl5` | 5 | 129 | 129 | 701 | 701 | 292 | 292 | Exact |

---

## 8. UOV

- **Spec:** `UOV-specification-round2-NIST.pdf`, Sec. 3.4 Table 4 (epk, esk, cpk, csk, sig).
- **Note:** `classic` = (epk, esk), `pkc` = (cpk, esk), `pkc_skc` = (cpk, csk).

| liboqs name | Level | liboqs PK | Spec PK | liboqs SK | Spec SK | liboqs Sig | Spec Sig | Result |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `OV-Is` | 1 | 412,160 | 412,160 | 348,704 | 348,704 | 96 | 96 | Exact |
| `OV-Ip` | 1 | 278,432 | 278,432 | 237,896 | 237,896 | 128 | 128 | Exact |
| `OV-III` | 3 | 1,225,440 | 1,225,440 | 1,044,320 | 1,044,320 | 200 | 200 | Exact |
| `OV-V` | 5 | 2,869,440 | 2,869,440 | 2,436,704 | 2,436,704 | 260 | 260 | Exact |
| `OV-Is-pkc` | 1 | 66,576 | 66,576 | 348,704 | 348,704 | 96 | 96 | Exact |
| `OV-Ip-pkc` | 1 | 43,576 | 43,576 | 237,896 | 237,896 | 128 | 128 | Exact |
| `OV-III-pkc` | 3 | 189,232 | 189,232 | 1,044,320 | 1,044,320 | 200 | 200 | Exact |
| `OV-V-pkc` | 5 | 446,992 | 446,992 | 2,436,704 | 2,436,704 | 260 | 260 | Exact |
| `OV-Is-pkc-skc` | 1 | 66,576 | 66,576 | 32 | 32 | 96 | 96 | Exact |
| `OV-Ip-pkc-skc` | 1 | 43,576 | 43,576 | 32 | 32 | 128 | 128 | Exact |
| `OV-III-pkc-skc` | 3 | 189,232 | 189,232 | 32 | 32 | 200 | 200 | Exact |
| `OV-V-pkc-skc` | 5 | 446,992 | 446,992 | 32 | 32 | 260 | 260 | Exact |

---

## Exclusions (spec content without an author implementation)

Only parameter sets that the authors implemented and shipped KATs for are integrated; liboqs adds no self-written code.

- **MAYO, Table 2.2 "Additional parameter sets":** illustrative trade-off points. MAYO-C implements only MAYO_1/2/3/5.
- **SDitH, Section 6:** the F256 instances and the TCitH-based proof system are described as possible future variants, with no code.
- **MQOM, Table 19:** a comparison with a VOLEitH-style variant; not a proposed parameter set.
