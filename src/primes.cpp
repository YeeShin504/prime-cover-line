#include "primes.hpp"

bool isPrime(const uint64_t num, const std::vector<uint64_t> &sieve, const uint64_t stop)
{
    for (uint64_t i = 0; i < stop; i++)
    {
        if (num % sieve[i] == 0)
            return false;
    }
    uint64_t div = (stop == 0) ? 2 : sieve[stop - 1];
    while (div * div <= num)
    {
        if (num % div == 0)
            return false;
        div++;
    }
    return true;
}

std::vector<uint64_t> getPrimes(const uint64_t size)
{
    std::vector<uint64_t> sieve(size);
    uint64_t num = 2;
    for (uint64_t i = 0; i < size; i++)
    {
        while (!isPrime(num, sieve, i))
        {
            num++;
        }
        sieve[i] = num;
        // std::cout << "Found prime: " << num << std::endl;
        num++;
    }
    return sieve;
}