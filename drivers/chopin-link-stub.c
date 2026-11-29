// SPDX-License-Identifier: GPL-2.0
/*
 * Weak stubs for symbols left unresolved after the MIUI-specific
 * display/charging/thermal bits were dropped from this tree.
 *
 * All definitions are __weak on purpose: if the real provider is ever
 * compiled in, the strong definition wins and these are ignored.
 * Behaviour is a safe no-op (success / zero), sufficient to satisfy the
 * linker without changing runtime behaviour of the rest of the kernel.
 */

#include <linux/compiler.h>
#include <linux/notifier.h>
#include <linux/types.h>

/* charger: extern int usb_otg; (C3T HQ-223303) */
int __weak usb_otg;

/* thermal cooler: setMaxBrightness("lcd-backlight", state, enable) */
int __weak setMaxBrightness(const char *name, int level, int enable)
{
	return 0;
}

/* IR transmitter: devm_rc_register_device(&pdev->dev, rcdev) */
struct device;
struct rc_dev;
int __weak devm_rc_register_device(struct device *parent, struct rc_dev *dev)
{
	return 0;
}

/* WLAN: emi_mpu_set_protection(&region_info) */
struct emi_region_info_t;
int __weak emi_mpu_set_protection(struct emi_region_info_t *region_info)
{
	return 0;
}

/* touchscreen: MIUI DRM notifier (guarded by MI_DRM_NOTIFIER) */
int __weak mi_disp_register_client(struct notifier_block *nb)
{
	return 0;
}

int __weak mi_disp_unregister_client(struct notifier_block *nb)
{
	return 0;
}

/* touchscreen: lockdown info from MIUI panel driver */
int __weak get_lockdown_info_for_nvt(unsigned char *p_lockdown_info)
{
	if (p_lockdown_info)
		p_lockdown_info[0] = 0;
	return 0;
}
