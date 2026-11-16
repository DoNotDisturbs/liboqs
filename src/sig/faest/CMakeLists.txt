# SPDX-License-Identifier: MIT

set(_FAEST_OBJS "")

# Round-2 REF v2.0.5 shared core. Upstream source is not modified.
add_library(faest_r2_ref_core OBJECT
    round2_ref/common/aes.c
    round2_ref/common/bavc.c
    round2_ref/common/compat.c
    round2_ref/common/cpu.c
    round2_ref/common/faest_aes_128.c
    round2_ref/common/faest_aes_192.c
    round2_ref/common/faest_aes_256.c
    round2_ref/common/faest_impl.c
    round2_ref/common/fields.c
    round2_ref/common/instances.c
    round2_ref/common/owf.c
    round2_ref/common/random_oracle.c
    round2_ref/common/randomness.c
    round2_ref/common/universal_hashing.c
    round2_ref/common/utils.c
    round2_ref/common/vole.c
    round2_ref/common/sha3/KeccakP-1600-opt64.c
    round2_ref/common/sha3/KeccakHash.c
    round2_ref/common/sha3/KeccakSponge.c
    round2_ref/params/faest_128s/faest_128s.c
    round2_ref/params/faest_192s/faest_192s.c
    round2_ref/params/faest_256s/faest_256s.c
    round2_ref/params/faest_em_128s/faest_em_128s.c
    round2_ref/params/faest_em_192s/faest_em_192s.c
    round2_ref/params/faest_em_256s/faest_em_256s.c
)
target_include_directories(faest_r2_ref_core PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/round2_ref/common
    ${CMAKE_CURRENT_LIST_DIR}/round2_ref/common/sha3
    ${CMAKE_CURRENT_LIST_DIR}/round2_ref/params/faest_128s
    ${CMAKE_CURRENT_LIST_DIR}/round2_ref/params/faest_192s
    ${CMAKE_CURRENT_LIST_DIR}/round2_ref/params/faest_256s
    ${CMAKE_CURRENT_LIST_DIR}/round2_ref/params/faest_em_128s
    ${CMAKE_CURRENT_LIST_DIR}/round2_ref/params/faest_em_192s
    ${CMAKE_CURRENT_LIST_DIR}/round2_ref/params/faest_em_256s
)
target_compile_definitions(faest_r2_ref_core PRIVATE OQS NDEBUG FAEST_EXPORT=)
target_compile_options(faest_r2_ref_core PRIVATE -Wno-psabi)

# Round-2 AVX2 v2.0.2 shared core. aes.cpp includes avx2/aes_impl.cpp itself.
add_library(faest_r2_avx2_core OBJECT
    round2_avx2/common/aes.cpp
    round2_avx2/common/faest.cpp
    round2_avx2/common/owf_proof.cpp
    round2_avx2/common/polynomials_constants.cpp
    round2_avx2/common/small_vole.cpp
    round2_avx2/common/vector_com.cpp
    round2_avx2/common/vole_commit.cpp
    round2_avx2/common/randomness_os.c
    round2_avx2/common/sha3/KeccakP-1600-times4-AVX2.c
    round2_avx2/common/sha3/KeccakP-1600-times2-SIMD128.c
    round2_avx2/common/sha3/SnP-implementations.c
    round2_avx2/common/sha3/KeccakHash.c
    round2_avx2/common/sha3/KeccakHash-times4.c
    round2_avx2/common/sha3/KeccakSponge.c
    round2_avx2/common/sha3/KeccakSponge-times4.c
    round2_avx2/common/sha3/KeccakP-1600-AVX2.s
)
target_include_directories(faest_r2_avx2_core PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common/sha3
)
target_compile_options(faest_r2_avx2_core PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-std=c2x>
    $<$<COMPILE_LANGUAGE:CXX>:-std=c++23>
    -mavx2 -maes -mpclmul -mbmi
)
target_compile_definitions(faest_r2_avx2_core PRIVATE
    OQS
    rand_bytes=OQS_FAEST_R2_AVX2_rand_bytes
    KeccakWidth1600_Sponge=OQS_FAEST_R2_AVX2_KeccakWidth1600_Sponge
    KeccakWidth1600_SpongeAbsorb=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorb
    KeccakWidth1600_SpongeAbsorbLastFewBits=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorbLastFewBits
    KeccakWidth1600_SpongeInitialize=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeInitialize
    KeccakWidth1600_SpongeSqueeze=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeSqueeze
    Keccak_HashFinal=OQS_FAEST_R2_AVX2_Keccak_HashFinal
    Keccak_HashInitialize=OQS_FAEST_R2_AVX2_Keccak_HashInitialize
    Keccak_HashSqueeze=OQS_FAEST_R2_AVX2_Keccak_HashSqueeze
    Keccak_HashUpdate=OQS_FAEST_R2_AVX2_Keccak_HashUpdate
)

add_library(faest_r2_avx2_api_faest_128s OBJECT round2_avx2/params/faest_128s/api.cpp)
target_include_directories(faest_r2_avx2_api_faest_128s PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common/sha3
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/params/faest_128s
)
target_compile_options(faest_r2_avx2_api_faest_128s PRIVATE -std=c++23 -mavx2 -maes -mpclmul -mbmi)
target_compile_definitions(faest_r2_avx2_api_faest_128s PRIVATE
    OQS
    rand_bytes=OQS_FAEST_R2_AVX2_rand_bytes
    KeccakWidth1600_Sponge=OQS_FAEST_R2_AVX2_KeccakWidth1600_Sponge
    KeccakWidth1600_SpongeAbsorb=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorb
    KeccakWidth1600_SpongeAbsorbLastFewBits=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorbLastFewBits
    KeccakWidth1600_SpongeInitialize=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeInitialize
    KeccakWidth1600_SpongeSqueeze=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeSqueeze
    Keccak_HashFinal=OQS_FAEST_R2_AVX2_Keccak_HashFinal
    Keccak_HashInitialize=OQS_FAEST_R2_AVX2_Keccak_HashInitialize
    Keccak_HashSqueeze=OQS_FAEST_R2_AVX2_Keccak_HashSqueeze
    Keccak_HashUpdate=OQS_FAEST_R2_AVX2_Keccak_HashUpdate
    crypto_sign_keypair=OQS_FAEST_R2_AVX2_FAEST_128S_crypto_sign_keypair
    crypto_sign=OQS_FAEST_R2_AVX2_FAEST_128S_crypto_sign
    crypto_sign_open=OQS_FAEST_R2_AVX2_FAEST_128S_crypto_sign_open
)

add_library(faest_r2_avx2_api_faest_192s OBJECT round2_avx2/params/faest_192s/api.cpp)
target_include_directories(faest_r2_avx2_api_faest_192s PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common/sha3
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/params/faest_192s
)
target_compile_options(faest_r2_avx2_api_faest_192s PRIVATE -std=c++23 -mavx2 -maes -mpclmul -mbmi)
target_compile_definitions(faest_r2_avx2_api_faest_192s PRIVATE
    OQS
    rand_bytes=OQS_FAEST_R2_AVX2_rand_bytes
    KeccakWidth1600_Sponge=OQS_FAEST_R2_AVX2_KeccakWidth1600_Sponge
    KeccakWidth1600_SpongeAbsorb=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorb
    KeccakWidth1600_SpongeAbsorbLastFewBits=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorbLastFewBits
    KeccakWidth1600_SpongeInitialize=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeInitialize
    KeccakWidth1600_SpongeSqueeze=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeSqueeze
    Keccak_HashFinal=OQS_FAEST_R2_AVX2_Keccak_HashFinal
    Keccak_HashInitialize=OQS_FAEST_R2_AVX2_Keccak_HashInitialize
    Keccak_HashSqueeze=OQS_FAEST_R2_AVX2_Keccak_HashSqueeze
    Keccak_HashUpdate=OQS_FAEST_R2_AVX2_Keccak_HashUpdate
    crypto_sign_keypair=OQS_FAEST_R2_AVX2_FAEST_192S_crypto_sign_keypair
    crypto_sign=OQS_FAEST_R2_AVX2_FAEST_192S_crypto_sign
    crypto_sign_open=OQS_FAEST_R2_AVX2_FAEST_192S_crypto_sign_open
)

add_library(faest_r2_avx2_api_faest_256s OBJECT round2_avx2/params/faest_256s/api.cpp)
target_include_directories(faest_r2_avx2_api_faest_256s PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common/sha3
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/params/faest_256s
)
target_compile_options(faest_r2_avx2_api_faest_256s PRIVATE -std=c++23 -mavx2 -maes -mpclmul -mbmi)
target_compile_definitions(faest_r2_avx2_api_faest_256s PRIVATE
    OQS
    rand_bytes=OQS_FAEST_R2_AVX2_rand_bytes
    KeccakWidth1600_Sponge=OQS_FAEST_R2_AVX2_KeccakWidth1600_Sponge
    KeccakWidth1600_SpongeAbsorb=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorb
    KeccakWidth1600_SpongeAbsorbLastFewBits=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorbLastFewBits
    KeccakWidth1600_SpongeInitialize=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeInitialize
    KeccakWidth1600_SpongeSqueeze=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeSqueeze
    Keccak_HashFinal=OQS_FAEST_R2_AVX2_Keccak_HashFinal
    Keccak_HashInitialize=OQS_FAEST_R2_AVX2_Keccak_HashInitialize
    Keccak_HashSqueeze=OQS_FAEST_R2_AVX2_Keccak_HashSqueeze
    Keccak_HashUpdate=OQS_FAEST_R2_AVX2_Keccak_HashUpdate
    crypto_sign_keypair=OQS_FAEST_R2_AVX2_FAEST_256S_crypto_sign_keypair
    crypto_sign=OQS_FAEST_R2_AVX2_FAEST_256S_crypto_sign
    crypto_sign_open=OQS_FAEST_R2_AVX2_FAEST_256S_crypto_sign_open
)

add_library(faest_r2_avx2_api_faest_em_128s OBJECT round2_avx2/params/faest_em_128s/api.cpp)
target_include_directories(faest_r2_avx2_api_faest_em_128s PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common/sha3
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/params/faest_em_128s
)
target_compile_options(faest_r2_avx2_api_faest_em_128s PRIVATE -std=c++23 -mavx2 -maes -mpclmul -mbmi)
target_compile_definitions(faest_r2_avx2_api_faest_em_128s PRIVATE
    OQS
    rand_bytes=OQS_FAEST_R2_AVX2_rand_bytes
    KeccakWidth1600_Sponge=OQS_FAEST_R2_AVX2_KeccakWidth1600_Sponge
    KeccakWidth1600_SpongeAbsorb=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorb
    KeccakWidth1600_SpongeAbsorbLastFewBits=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorbLastFewBits
    KeccakWidth1600_SpongeInitialize=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeInitialize
    KeccakWidth1600_SpongeSqueeze=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeSqueeze
    Keccak_HashFinal=OQS_FAEST_R2_AVX2_Keccak_HashFinal
    Keccak_HashInitialize=OQS_FAEST_R2_AVX2_Keccak_HashInitialize
    Keccak_HashSqueeze=OQS_FAEST_R2_AVX2_Keccak_HashSqueeze
    Keccak_HashUpdate=OQS_FAEST_R2_AVX2_Keccak_HashUpdate
    crypto_sign_keypair=OQS_FAEST_R2_AVX2_FAEST_EM_128S_crypto_sign_keypair
    crypto_sign=OQS_FAEST_R2_AVX2_FAEST_EM_128S_crypto_sign
    crypto_sign_open=OQS_FAEST_R2_AVX2_FAEST_EM_128S_crypto_sign_open
)

add_library(faest_r2_avx2_api_faest_em_192s OBJECT round2_avx2/params/faest_em_192s/api.cpp)
target_include_directories(faest_r2_avx2_api_faest_em_192s PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common/sha3
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/params/faest_em_192s
)
target_compile_options(faest_r2_avx2_api_faest_em_192s PRIVATE -std=c++23 -mavx2 -maes -mpclmul -mbmi)
target_compile_definitions(faest_r2_avx2_api_faest_em_192s PRIVATE
    OQS
    rand_bytes=OQS_FAEST_R2_AVX2_rand_bytes
    KeccakWidth1600_Sponge=OQS_FAEST_R2_AVX2_KeccakWidth1600_Sponge
    KeccakWidth1600_SpongeAbsorb=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorb
    KeccakWidth1600_SpongeAbsorbLastFewBits=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorbLastFewBits
    KeccakWidth1600_SpongeInitialize=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeInitialize
    KeccakWidth1600_SpongeSqueeze=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeSqueeze
    Keccak_HashFinal=OQS_FAEST_R2_AVX2_Keccak_HashFinal
    Keccak_HashInitialize=OQS_FAEST_R2_AVX2_Keccak_HashInitialize
    Keccak_HashSqueeze=OQS_FAEST_R2_AVX2_Keccak_HashSqueeze
    Keccak_HashUpdate=OQS_FAEST_R2_AVX2_Keccak_HashUpdate
    crypto_sign_keypair=OQS_FAEST_R2_AVX2_FAEST_EM_192S_crypto_sign_keypair
    crypto_sign=OQS_FAEST_R2_AVX2_FAEST_EM_192S_crypto_sign
    crypto_sign_open=OQS_FAEST_R2_AVX2_FAEST_EM_192S_crypto_sign_open
)

add_library(faest_r2_avx2_api_faest_em_256s OBJECT round2_avx2/params/faest_em_256s/api.cpp)
target_include_directories(faest_r2_avx2_api_faest_em_256s PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/common/sha3
    ${CMAKE_CURRENT_LIST_DIR}/round2_avx2/params/faest_em_256s
)
target_compile_options(faest_r2_avx2_api_faest_em_256s PRIVATE -std=c++23 -mavx2 -maes -mpclmul -mbmi)
target_compile_definitions(faest_r2_avx2_api_faest_em_256s PRIVATE
    OQS
    rand_bytes=OQS_FAEST_R2_AVX2_rand_bytes
    KeccakWidth1600_Sponge=OQS_FAEST_R2_AVX2_KeccakWidth1600_Sponge
    KeccakWidth1600_SpongeAbsorb=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorb
    KeccakWidth1600_SpongeAbsorbLastFewBits=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeAbsorbLastFewBits
    KeccakWidth1600_SpongeInitialize=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeInitialize
    KeccakWidth1600_SpongeSqueeze=OQS_FAEST_R2_AVX2_KeccakWidth1600_SpongeSqueeze
    Keccak_HashFinal=OQS_FAEST_R2_AVX2_Keccak_HashFinal
    Keccak_HashInitialize=OQS_FAEST_R2_AVX2_Keccak_HashInitialize
    Keccak_HashSqueeze=OQS_FAEST_R2_AVX2_Keccak_HashSqueeze
    Keccak_HashUpdate=OQS_FAEST_R2_AVX2_Keccak_HashUpdate
    crypto_sign_keypair=OQS_FAEST_R2_AVX2_FAEST_EM_256S_crypto_sign_keypair
    crypto_sign=OQS_FAEST_R2_AVX2_FAEST_EM_256S_crypto_sign
    crypto_sign_open=OQS_FAEST_R2_AVX2_FAEST_EM_256S_crypto_sign_open
)

add_library(faest_r2_wrappers OBJECT
    sig_faest_128s_ref.c
    sig_faest_192s_ref.c
    sig_faest_256s_ref.c
    sig_faest_em_128s_ref.c
    sig_faest_em_192s_ref.c
    sig_faest_em_256s_ref.c
    sig_faest_128s_avx2.c
    sig_faest_192s_avx2.c
    sig_faest_256s_avx2.c
    sig_faest_em_128s_avx2.c
    sig_faest_em_192s_avx2.c
    sig_faest_em_256s_avx2.c
)
target_include_directories(faest_r2_wrappers PRIVATE ${CMAKE_CURRENT_LIST_DIR})

set(_FAEST_OBJS
    $<TARGET_OBJECTS:faest_r2_ref_core>
    $<TARGET_OBJECTS:faest_r2_avx2_core>
    $<TARGET_OBJECTS:faest_r2_wrappers>
    $<TARGET_OBJECTS:faest_r2_avx2_api_faest_128s>
    $<TARGET_OBJECTS:faest_r2_avx2_api_faest_192s>
    $<TARGET_OBJECTS:faest_r2_avx2_api_faest_256s>
    $<TARGET_OBJECTS:faest_r2_avx2_api_faest_em_128s>
    $<TARGET_OBJECTS:faest_r2_avx2_api_faest_em_192s>
    $<TARGET_OBJECTS:faest_r2_avx2_api_faest_em_256s>
)
set(FAEST_OBJS ${_FAEST_OBJS} PARENT_SCOPE)
