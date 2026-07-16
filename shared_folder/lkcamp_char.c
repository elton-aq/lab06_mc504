// SPDX-License-Identifier: GPL-2.0-only
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/string.h>

#define BUF_SIZE 256

static dev_t lkcamp_dev;
static struct cdev lkcamp_cdev;

static char device_buffer[BUF_SIZE];
static size_t data_size = 0;

static ssize_t lkcamp_read(struct file *file, char __user *buf,
                             size_t size, loff_t *ppos)
{
    return simple_read_from_buffer(buf, size, ppos, device_buffer, data_size);
}

static ssize_t lkcamp_write(struct file *file, const char __user *buf,
                              size_t size, loff_t *ppos)
{
    if (size > BUF_SIZE)
        size = BUF_SIZE;

    if (copy_from_user(device_buffer, buf, size))
        return -EFAULT;

    data_size = size;
    return size;
}

static struct file_operations lkcamp_fops = {
    .read = lkcamp_read,
    .write = lkcamp_write,
};

static int __init lkcamp_init(void)
{
    int ret;

    ret = alloc_chrdev_region(&lkcamp_dev, 0, 1, "lkcamp");
    if (ret)
        pr_err("Failed to allocate device number\n");

    cdev_init(&lkcamp_cdev, &lkcamp_fops);

    ret = cdev_add(&lkcamp_cdev, lkcamp_dev, 1);
    if (ret)
        pr_err("Char device registration failed\n");

    pr_info("LKCAMP driver initialized!\n");

    return 0;
}

static void __exit lkcamp_exit(void)
{
    cdev_del(&lkcamp_cdev);
    unregister_chrdev_region(lkcamp_dev, 1);

    pr_info("LKCAMP driver exiting!\n");
}

module_init(lkcamp_init);
module_exit(lkcamp_exit);

MODULE_AUTHOR("Elton");
MODULE_DESCRIPTION("Buffer driver");
MODULE_LICENSE("GPL");