#ifndef PRIMES_HPP
#define PRIMES_HPP

#include <cstdint>
#include <vector>

std::vector<uint64_t> getPrimes(const uint64_t size);
bool isPrime(const uint64_t num, const std::vector<uint64_t> &sieve, const uint64_t stop);

#endif