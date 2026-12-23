set pagination off
set print thread-events off
handle SIGSEGV nostop noprint pass
handle SIGBUS nostop noprint pass
handle SIGUSR1 nostop noprint pass
handle SIGUSR2 nostop noprint pass
handle SIGPIPE nostop noprint pass
set breakpoint pending on
rbreak luaG_typeerror
commands
silent
printf "TYPEERR\n"
bt 30
continue
end
run
