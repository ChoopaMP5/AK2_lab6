#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/printk.h>

#include "hello1.h"

MODULE_AUTHOR("Serhii Popovych <serhii.popovych@globallogic.com>");
MODULE_DESCRIPTION("Hello1: List management and printing functionality");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_event {
    struct list_head list;
    ktime_t t_before;
    ktime_t t_after;
};

static LIST_HEAD(hello_list);

static int hello_call_count = 0;

void print_hello(void)
{
    struct hello_event *ev;

    hello_call_count++;

    if (hello_call_count == 5) {
        pr_err("hello1: simulating kmalloc failure on call %d\n", hello_call_count);
        ev = NULL;
    } else {
        ev = kmalloc(sizeof(*ev), GFP_KERNEL);
    }

    if (!ev) {
        pr_err("hello1: kmalloc failed (call %d)\n", hello_call_count);
        return;
    }

    ev->t_before = ktime_get();

    pr_emerg("Hello, world!\n");

    ev->t_after = ktime_get();

    INIT_LIST_HEAD(&ev->list);
    list_add_tail(&ev->list, &hello_list);
}

EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
    pr_info("hello1: module loaded\n");
    return 0;
}

static void __exit hello1_exit(void)
{
    struct hello_event *pos, *tmp;

    pr_info("hello1: unloading module, printing stats:\n");

    list_for_each_entry_safe(pos, tmp, &hello_list, list) {
        s64 duration = ktime_to_ns(ktime_sub(pos->t_after, pos->t_before));

        pr_info("hello1: print took %lld ns\n", (long long)duration);

        list_del(&pos->list);
        kfree(pos);
    }
}

module_init(hello1_init);
module_exit(hello1_exit);

