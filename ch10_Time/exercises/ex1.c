Given

clock_t is unsigned 32-bit → it wraps after 2^32 ticks.

Wrap period = (2^32) / (ticks_per_second) seconds.

For times()

sysconf(_SC_CLK_TCK) = 100 ticks/second

Seconds to wrap:

2^32/1000000 = 42,949,672.96 s

In days:

42,949,672.96/86,400 = 497.10 days

In years (365.2425 d/yr):

1.36 years

Answer: 42.95 million seconds ≈ 497.1 days ≈ 1.36 years.


For clock()

Do the same with CLOCKS_PER_SEC.

On typical Linux/glibc, CLOCKS_PER_SEC = 1,000,000.

Seconds to wrap:

4,294.967296 s

In minutes:

71.58 minutes

In hours:

1.19 hours

Answer (with 1,000,000): ~4,295 s ≈ 71.6 min ≈ 1.19 h.
