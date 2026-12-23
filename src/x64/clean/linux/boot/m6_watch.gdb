set pagination off
set print thread-events off
handle SIGSEGV nostop noprint pass
handle SIGBUS nostop noprint pass
handle SIGUSR1 nostop noprint pass
handle SIGUSR2 nostop noprint pass
handle SIGPIPE nostop noprint pass
break x32::test_after
run
delete 1
watch *(int*)0xF88C30
commands
silent
printf "WATCH F88C30 = %08X\n", *(int*)0xF88C30
bt 12
continue
end
continue
