add_executable(test_sha1 ./sha/test_sha1.c)
target_link_libraries(test_sha1 PRIVATE ggtotp_crypto)
add_test(NAME sha1 COMMAND test_sha1)

add_executable(test_sha2 ./sha/test_sha2.c)
target_link_libraries(test_sha2 PRIVATE ggtotp_crypto)
add_test(NAME sha2 COMMAND test_sha2)

add_executable(test_sha3 ./sha/test_sha3.c)
target_link_libraries(test_sha3 PRIVATE ggtotp_crypto)
add_test(NAME sha3 COMMAND test_sha3)
