set terminal pngcairo size 800,600
set output 'Graphic.png'
set title "График функции и касательная"
set xlabel "x"
set ylabel "y"
set xrange[-5:5]
set yrange[-10:10]
set grid

plot 'points1.txt' using 1:2 with lines lw 2 lc rgb "black" title "f(x)", \
3.21082*((x-1)**0)/1 + 2.40496*((x-1)**1)/1 + -1.94415*((x-1)**2)/2 with lines lw 2 lc rgb "purple" title "F(x)", \
2.40496*(x - 1) + 3.21082 with lines lw 2 lc rgb "green" title "g(x)", \
'-' with points pt 7 lc rgb "red" title "f(1)"
1 3.21082
e