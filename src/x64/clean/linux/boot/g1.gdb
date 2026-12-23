set pagination off
handle SIGSEGV nostop noprint pass
handle SIGBUS nostop noprint pass
break *0x713f7cd8
run
printf "rbx=%lx esi(fn)=%x\n", $rbx, *(unsigned*)$rsp
break *0x713f7cdd
continue
printf "after rbx=%lx\n", $rbx
