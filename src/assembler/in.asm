.program ;; 8192
imov r1, 2 ;; 8193
mov r2, r1 ;; 8197
ijmp mylabel ;; 8200
mov r5, r1 ;; 8203
halt ;; 8206

mylabel:
imov r1, 2 ;; 8207
