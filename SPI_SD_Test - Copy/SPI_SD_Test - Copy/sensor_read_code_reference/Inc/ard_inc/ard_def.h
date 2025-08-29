#pragma once

#ifndef ARD_HG_DEF_H
#define ARD_HG_DEF_H

typedef enum {
    ARD_STATUS_OK = 0,
    ARD_STATUS_ERROR = 1,
} ard_status_t;


#define ARD_UTIL_CONCAT_PREPROC(a, b) a##b
#define ARD_IMPL_UTIL_STATIC_ASSERT_2(tok, line) ARD_UTIL_CONCAT_PREPROC(tok, line)
#define ARD_UTIL_STATIC_ASSERT(x, msg) typedef unsigned char ARD_IMPL_UTIL_STATIC_ASSERT_2(ard_impl_STATIC_ASSERT_FAILED_at_line_, __LINE__)[(x) ? 1 : -1]

#endif // ARD_HG_DEF_H
