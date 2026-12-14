.program
imov r1, 2
mov r2, r1
ijmp mylabel
halt

mylabel:
iadd r2, 3
halt
