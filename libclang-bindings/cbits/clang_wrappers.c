#include <stdlib.h>

#include "clang_wrappers.h"

/**
 * Traversing the AST with cursors
 *
 * We need a function pointer to `wrap_visitor`, so this cannot be defined as
 * `static inline` in the header file.
 */

enum CXChildVisitResult wrap_visitor(CXCursor cursor, CXCursor parent, CXClientData client_data) {
    WrapCXCursorVisitor visitor = client_data;
    return visitor(&cursor, &parent);
}

/**
 * Miscellaneous utility functions
 *
 * We need a function pointer to `wrap_CXInclusionVisitor`, so this cannot be
 * defined as `static inline` in the header file.
 */

void wrap_CXInclusionVisitor(CXFile included_file, CXSourceLocation * inclusion_stack, unsigned include_len, CXClientData client_data) {
  WrapCXInclusionVisitor visitor = client_data;
  visitor (included_file, inclusion_stack, include_len);
}

/**
 * Debugging
 */

void clang_breakpoint(void) {
    static int i = 0;
    fprintf(stderr, "clang_breakpoint: %d\n", ++i);
}

