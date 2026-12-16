#ifndef CLANG_WRAPPERS_H
#define CLANG_WRAPPERS_H

#include "libclang_version.h"

#if LIBCLANG_VERSION_MAJOR == 21
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
#include <clang-c/Index.h>
#if LIBCLANG_VERSION_MAJOR == 21
#pragma GCC diagnostic pop
#endif

#include <stdio.h>
#include "clang_wrappers_ffi.h"

/**
 * Wrappers for clang functions that take structs, or return them, by value.
 *
 * For functions that return structs by value, we instead expect a buffer to be
 * preallocated Haskell-side.
 */

/**
 * Traversing the AST with cursors
 *
 * <https://clang.llvm.org/doxygen/group__CINDEX__CURSOR__TRAVERSAL.html>
 *
 * NOTE: The visitor is passed the two cursors as pointers, but those pointers
 * are pointers to the /stack/. If these pointers can outlive their scope, then
 * the visitor should copy them to the heap.
 */

typedef enum CXChildVisitResult(*WrapCXCursorVisitor)(CXCursor* cursor, CXCursor* parent);

enum CXChildVisitResult wrap_visitor(CXCursor cursor, CXCursor parent, CXClientData client_data);

static inline unsigned wrap_visitChildren(const CXCursor* parent, WrapCXCursorVisitor visitor) {
    return clang_visitChildren(*parent, &wrap_visitor, visitor);
}

/**
 * Type information for CXCursors
 *
 * <https://clang.llvm.org/doxygen/group__CINDEX__TYPES.html>
 */

static inline enum CXTypeKind wrap_cxtKind(const CXType* type) {
    return type->kind;
}

static inline signed int wrap_compareTypes(const CXType *A, const CXType *B) {
    if (A->data[0] < B->data[0]) {
        return -1;
    } else if (A->data[0] > B->data[0]) {
        return +1;
    } else {
        if (A->data[1] < B->data[1]) {
            return -1;
        } else if(A->data[1] > B->data[1]) {
            return +1;
        } else {
            return 0;
        }
    }
}

/**
 * Call `clang_getUnqualifiedType`
 *
 * This function does not exist in versions before Clang 16.  This function acts
 * as a no-op in that case, and `result` should not be used.
 *
 * Calling this function with an invalid CT results in a segfault.
 */
static inline void wrap_getUnqualifiedType(const CXType* CT, CXType* result) {
    #if CINDEX_VERSION_MINOR >= 63
        *result = clang_getUnqualifiedType(*CT);
    #endif
}

/**
 * Miscellaneous utility functions
 *
 * <https://clang.llvm.org/doxygen/group__CINDEX__MISC.html>
 */

// `CXInclusionVisitor` without `CXClientData`
//
// This is the visitor function type that we will use in Haskell. We do not need
// the `CXClientData` argument in Haskell, because the IO action can have
// arbitrary data in its closure.
typedef void (*WrapCXInclusionVisitor)(CXFile included_file, CXSourceLocation * inclusion_stack, unsigned include_len);

// Convert a `WrapCXInclusionVisitor` to a `CXInclusionVisitor`
//
// Even if we use `WrapCXInclusionVisitor` in Haskell, `clang_getInclusions`
// still expects a `CXInclusionVisitor`.
//
// NOTE: the `CXClientData` argument should store a `WrapCXInclusionVisitor`.
void wrap_CXInclusionVisitor(CXFile included_file, CXSourceLocation * inclusion_stack, unsigned include_len, CXClientData client_data);

static inline void wrap_getInclusions(CXTranslationUnit tu, WrapCXInclusionVisitor visitor) {
  clang_getInclusions(tu, &wrap_CXInclusionVisitor, visitor);
}

/**
 * Debugging
 */

void clang_breakpoint(void);

#endif
