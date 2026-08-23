#include <linux/module.h>
#include <linux/platform_device.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Leela");

static void fake_device_release(struct device *dev)
{
    pr_info("fake_device: released\n");
}

static struct platform_device fake_device = {
    .name = "gpioled",
    .id   = -1,
    .dev  = {
        .release = fake_device_release,
    },
};

static int __init fake_device_init(void)
{
    pr_info("fake_device: registering device\n");
    return platform_device_register(&fake_device);
}

static void __exit fake_device_exit(void)
{
    pr_info("fake_device: unregistering device\n");
    platform_device_unregister(&fake_device);
}

module_init(fake_device_init);
module_exit(fake_device_exit);
