Whether submitting as a group or individually, every submission must include a README file containing the following information:

1. Luis Duque
2. *Luis
3. 6410684
4. lduqu009@fiu,edu
5. Tried testing on MacOS but specifically for this, it seems pthread_t is handled differently,
printing as an unsigned long proved troublesome.
I was also having issues uploading this up to ocelot and testing the results, but I tried following
the specifications as close as possible to ensure functionality.
The main issue stems from the %lu specifier when printing, my system needs %p to work, but
part of the mandatory code that cannot be changed uses %lu so it cannot compile.