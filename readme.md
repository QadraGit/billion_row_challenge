make clean
make -j$(nproc)

# Prefixing with 'time' will show you exactly how fast the generator runs
time ./gen 1000000000 > measurements.txt

time ./brc measurements.txt
make clean
make -j12
time ./brc measurements.txt
