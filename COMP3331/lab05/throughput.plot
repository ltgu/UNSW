set xlabel "Time (seconds)"
set ylabel "Throughput (Mbps)"
set key bel
plot "tcp1.tr" title "TCP Flow 1" w lp, \
     "tcp2.tr" title "TCP Flow 2" w lp
pause -1