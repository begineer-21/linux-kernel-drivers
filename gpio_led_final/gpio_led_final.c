#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/gpio/consumer.h>

#define DEVICE_NAME "myled"

static dev_t dev;
static struct cdev my_cdev;
static struct class *my_class;
static struct gpio_desc *led_gpio;

static ssize_t myled_write(struct file *file,
                           const char __user *buf,
                           size_t len,
                           loff_t *offset)
{
    char value;

    if (copy_from_user(&value, buf, 1))
        return -EFAULT;

    if (value == '1') {
        gpiod_set_value(led_gpio, 1);
        pr_info("myled: LED ON\n");
    } else if (value == '0') {
        gpiod_set_value(led_gpio, 0);
        pr_info("myled: LED OFF\n");
    }else {
    return -EINVAL;
}

    return len;
}

static const struct file_operations myled_fops = {
    .owner = THIS_MODULE,
    .write = myled_write,
};


static int gpioled_probe(struct platform_device *pdev)
{
    pr_info("gpioled: probe called\n");

    led_gpio = devm_gpiod_get(&pdev->dev, NULL, GPIOD_OUT_LOW);
    if (IS_ERR(led_gpio)) {
        pr_err("gpioled: failed to get GPIO\n");
        return PTR_ERR(led_gpio);
    }

    alloc_chrdev_region(&dev, 0, 1, DEVICE_NAME);

    cdev_init(&my_cdev, &myled_fops);

    cdev_add(&my_cdev, dev, 1);

    my_class = class_create(THIS_MODULE, "myled_class");

    device_create(my_class, NULL, dev, NULL, DEVICE_NAME);

    pr_info("gpioled: /dev/myled created\n");

    return 0;
}

static int gpioled_remove(struct platform_device *pdev)
{
    pr_info("gpioled: remove called\n");
    device_destroy(my_class, dev);
   class_destroy(my_class);
   cdev_del(&my_cdev);
   unregister_chrdev_region(dev, 1);
    return 0;
}

static const struct of_device_id gpioled_of_match[] = {
    {
        .compatible = "leela,gpioled",
    },
    { }
};

MODULE_DEVICE_TABLE(of, gpioled_of_match);

static struct platform_driver gpioled_driver = {
    .probe  = gpioled_probe,
    .remove = gpioled_remove,

    .driver = {
        .name = "gpioled",
        .of_match_table = gpioled_of_match,
    },
};

module_platform_driver(gpioled_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Leela");
MODULE_DESCRIPTION("MYS-6ULL GPIO LED platform driver");
