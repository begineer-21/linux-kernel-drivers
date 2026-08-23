#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int gpioled_probe(struct platform_device *pdev)
{
    pr_info("gpioled: probe called\n");

    return 0;
}

static int gpioled_remove(struct platform_device *pdev)
{
    pr_info("gpioled: remove called\n");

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
MODULE_DESCRIPTION("Simple GPIO LED platform driver");
