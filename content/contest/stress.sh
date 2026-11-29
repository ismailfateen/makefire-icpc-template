for ((i=1; ; ++i)) do 
    ./gen $i > int 
    ./brute < int > out1 
    ./main < int > out2 
    diff -w out1 out2 || break 
    echo "AC $i"
done