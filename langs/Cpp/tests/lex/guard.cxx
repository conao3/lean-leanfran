// A comment before the guard.
#ifndef LEANFRAN_GUARD_HPP
#define LEANFRAN_GUARD_HPP
namespace a {
int always();
#if defined(X) && \
    X > 1
int one();
# ifdef Y
int two();
# endif
#elif Z
int three();
#else
int four();
#endif
}
LEANFRAN_MODEL() int after();
#endif /* LEANFRAN_GUARD_HPP */
