for i in 10 100 1000 2500 5000 10000 20000 30000 50000
do
    ./gen $i R > "data_R_$i"
    ./gen $i A > "data_A_$i"
    ./gen $i D > "data_D_$i"
done