si
si
si
si
si

b start.c:58
c
p main
p/x $mepc
si

b kernel/proc.c:433
c
p cpus[$tp]->proc->name

tbreak exec
disable 2
c
finish
p cpus[$tp]->proc->name
