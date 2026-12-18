#pragma once
/* C interface to P45Theme, so the theme builder can be used from C as
 * well as C++. All functions return 0 on success unless noted. */
#ifdef __cplusplus
extern "C" {
#endif

const char* p45theme_version(void);
/* Writes the palette CSS for "dark" or "light" into buffer.
 * Returns the number of bytes needed (excluding the NUL terminator). */
int p45theme_palette_css(const char* variant, char* buffer, int buffer_size);
/* Builds a theme bundle. force != 0 allows a non-empty output directory. */
int p45theme_build(const char* out_dir, const char* variant, int force);
/* Validates a theme bundle. Returns 0 when valid, 1 when invalid. */
int p45theme_validate(const char* theme_dir);

#ifdef __cplusplus
}
#endif
