add_executable(test_sha1 test_sha1.c)
target_link_libraries(test_sha1 PRIVATE ggtotp_crypto)
add_test(NAME sha1 COMMAND test_sha1)
