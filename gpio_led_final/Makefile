obj-m := gpio_led_final.o

KDIR := /home/leela/yoctotutor/build/tmp/work-shared/mys-6ull/kernel-build-artifacts
PWD := $(shell pwd)

CROSS_COMPILE := arm-poky-linux-gnueabi-

all:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=arm CROSS_COMPILE=$(CROSS_COMPILE) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
