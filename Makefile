OBJS = vpnclient.o udp.o tun.o tcp.o thread.o
vpnclient: $(OBJS)
	gcc -o $@ $^ -lpthread
%.o: %.c
	gcc -c $<

