#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/errno.h>
#include <linux/bug.h> 

#include "hello1.h"

MODULE_AUTHOR("Serhii Popovych <serhii.popovych@globallogic.com>");
MODULE_DESCRIPTION("Hello2: Parameter handler and caller");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to print 'Hello, world!' (uint). Default=1");

static int __init hello2_init(void)
{
	unsigned int i;

	pr_info("hello2: module loaded with count=%u\n", count);

	if (count == 0 || (count >= 5 && count <= 10)) {
		pr_warn("hello2: parameter 'count' = %u — warning (0 or between 5 and 10).\n", count);
	}

	BUG_ON(count > 10);

	for (i = 0; i < count; ++i) {
		print_hello();
	}

	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
