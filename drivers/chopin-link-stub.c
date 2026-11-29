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

/* ---- batch 2: MDPM / PBM / RC symbols ---- */

/* PBM: register_dlpt_notify(&kicker_pbm_by_dlpt, DLPT_PRIO_PBM) */
int __weak register_dlpt_notify(void (*dlpt_callback)(unsigned int), int i)
{
	return 0;
}

/* MDPM platform functions (mt6893 platform file not built) */
void __weak init_md1_section_level(u32 *share_mem) { }
void __weak init_version_check(u32 *share_mem) { }
unsigned int __weak get_md1_status_reg(void) { return 0; }
unsigned int __weak get_md1_scenario_by_shm(u32 *share_mem) { return 0; }
int __weak get_md1_scenario_power(unsigned int scenario, int power_type, void *status)
{
	return 0;
}
int __weak get_md1_tx_power(int scenario, u32 *share_mem, int power_type, void *status)
{
	return 0;
}

/* IR transmitter: devm_rc_allocate_device (partner of register) */
struct rc_dev;
struct device;
/* enum rc_driver_type cannot be forward-declared by value in C: the compiler
 * has no idea of its underlying width and reports "incomplete type".  The
 * real prototype (drivers/media/rc/rc-main.c) takes enum rc_driver_type, but
 * including <media/rc-core.h> would drag the whole RC stack into this unit.
 * On the ABI an enum is passed as an int and the linker resolves purely by
 * symbol name, so declare the stub parameter as int instead.
 */
struct rc_dev *__weak devm_rc_allocate_device(struct device *dev, int type)
{
	return NULL;
}
