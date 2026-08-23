#include<linux/init.h>
#include<linux/module.h>
#include<linux/fs.h>
#include<linux/uaccess.h>
#include<linux/device.h>
#include<linux/cdev.h>


MODULE_LICENSE("GPL");
MODULE_AUTHOR("Leela");

#define DEVICE_NAME "mychardev"
static dev_t dev;
static struct cdev my_cdev;
static struct class* my_class;
static struct device* my_device;

static int dev_open(struct inode *inode, struct file *file)
{
    printk(KERN_INFO "mychardev: device opened\n");
    return 0;
}

static int dev_release(struct inode *inode, struct file *file)
{
    printk(KERN_INFO "mychardev: device closed\n");
    return 0;
}

static ssize_t dev_write(struct file *file, const char __user *buf,
                         size_t len, loff_t *offset)
{
	char kernel_buffer[256]={0};
	if(copy_from_user(kernel_buffer, buf, len)){
		printk(KERN_INFO "Failed to copy from the user...\n");
		return -EFAULT;
	}
    printk(KERN_INFO "mychardev: received meassage is %s...\n", kernel_buffer);
    return len;
}

static struct file_operations fops = {
    .open    = dev_open,
    .release = dev_release,
    .write   = dev_write,
};


static int __init chardev_init(void)
{
    if (alloc_chrdev_region(&dev, 0, 1, DEVICE_NAME) < 0) {
    printk(KERN_ERR "Failed to allocate device number\n");
    return -1;
     }

      printk(KERN_INFO "Major = %d Minor = %d\n",
       MAJOR(dev), MINOR(dev));

     cdev_init(&my_cdev, &fops);

    if (cdev_add(&my_cdev, dev, 1) < 0) {
    printk(KERN_ERR "Failed to add cdev\n");
    unregister_chrdev_region(dev, 1);
    return -1;
    } 

    my_class = class_create(THIS_MODULE, "mychardev_class");
    if(IS_ERR(my_class))
    {
	   cdev_del(&my_cdev);
           unregister_chrdev_region(dev, 1);
	   return PTR_ERR(my_class);
    }

    my_device = device_create(my_class, NULL, dev, NULL, DEVICE_NAME);
   if (IS_ERR(my_device)) {
    class_destroy(my_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(dev, 1);
    return PTR_ERR(my_device);} 
    return 0;
}

static void __exit chardev_exit(void)
{
   device_destroy(my_class, dev);
    class_destroy(my_class);
    unregister_chrdev_region(dev, 1);
    printk(KERN_INFO "mychardev: unregistered\n");
}

module_init(chardev_init);
module_exit(chardev_exit);


