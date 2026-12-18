set terminal pngcairo size 800,600
set output 'Graphic.png'
set title "График функции и касательная"
set xlabel "x"
set ylabel "y"
set grid

plot 'points1.txt' using 1:2 with lines lw 2 lc rgb "black" title "f(x)", \
18.1455*(x - 1) + -0.908659 with lines lw 2 title "g(x)", \
'-' with points pt 7 lc rgb "red" title "f(1)"
1 -0.908659
e