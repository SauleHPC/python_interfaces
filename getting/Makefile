CFLAGS=-I/usr/include/python3.13 -fPIC
LDFLAGS = -shared

mymodule.so: dummy.o
	$(LD) $(LDFLAGS) -o $@ $^
