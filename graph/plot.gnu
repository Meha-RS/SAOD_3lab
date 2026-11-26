# --- ОБЩИЕ НАСТРОЙКИ ---
set terminal png size 1000,500 font "Times New Roman, 14"
set style line 1 lc rgb "red" lt 1 lw 2 pt 9 ps 2
set style line 2 lc rgb "blue" lt 1 lw 2 pt 7 ps 2
set style line 3 lc rgb "green" lt 1 lw 2 pt 5 ps 2
set style line 4 lc rgb "magenta" lt 1 lw 2 pt 11 ps 2
set grid
set border lw 2
set key top left

# ==========================================
# ГРАФИК 1.1: Таблица 1, все 4 линии
# ==========================================
set output "plot1_all.png"
set xlabel "Количество элементов" font "Times New Roman, 16"
set ylabel "Время одной операции, мкс" rotate by 90 font "Times New Roman, 16"
set xtics 50000
set mxtics 2
set format x "%6.0f"
set format y "%.2f"
unset logscale y

plot "plot1.dat" using 1:($2 * 1000000) title "minheap extractmin" with linespoints ls 1, \
     "plot1.dat" using 1:($3 * 1000000) title "fibheap extractmin" with linespoints ls 2, \
     "plot1.dat" using 1:($4 * 1000000) title "minheap decrease" with linespoints ls 3, \
     "plot1.dat" using 1:($5 * 1000000) title "fibheap decrease" with linespoints ls 4

# ==========================================
# ГРАФИК 1.2: Таблица 1, без fibheap extractmin
# ==========================================
set output "plot1_no_fib_ext.png"
plot "plot1.dat" using 1:($2 * 1000000) title "minheap extractmin" with linespoints ls 1, \
     "plot1.dat" using 1:($4 * 1000000) title "minheap decrease" with linespoints ls 3, \
     "plot1.dat" using 1:($5 * 1000000) title "fibheap decrease" with linespoints ls 4

# ==========================================
# ГРАФИК 2.1: Таблица 2, обычная шкала
# ==========================================
set output "plot2_all.png"
set ylabel "Суммарное время, мкс" rotate by 90 font "Times New Roman, 16"
plot "plot2.dat" using 1:($2 * 1000000) title "minheap extractmin (all)" with linespoints ls 1, \
     "plot2.dat" using 1:($3 * 1000000) title "fibheap extractmin (all)" with linespoints ls 2, \
     "plot2.dat" using 1:($4 * 1000000) title "minheap decrease (all)" with linespoints ls 3, \
     "plot2.dat" using 1:($5 * 1000000) title "fibheap decrease (all)" with linespoints ls 4

# ==========================================
# ГРАФИК 2.2: Таблица 2, логарифмическая шкала
# ==========================================
set output "plot2_log.png"
set logscale y 10
plot "plot2.dat" using 1:($2 * 1000000) title "minheap extractmin (all)" with linespoints ls 1, \
     "plot2.dat" using 1:($3 * 1000000) title "fibheap extractmin (all)" with linespoints ls 2, \
     "plot2.dat" using 1:($4 * 1000000) title "minheap decrease (all)" with linespoints ls 3, \
     "plot2.dat" using 1:($5 * 1000000) title "fibheap decrease (all)" with linespoints ls 4