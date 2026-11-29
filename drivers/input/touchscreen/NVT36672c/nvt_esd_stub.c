/* chopin 4.19 port fallback: MIUI's g_esd_ctx is defined in mtk_disp_recovery.c
 * only under CONFIG_DRM_PANEL_K10A_* which is absent in this tree.  Provide a
 * NULL instance so the touch ESD-TE handoff degrades to no-op and links. */
#include <linux/atomic.h>
#include <linux/wait.h>
#include <linux/sched.h>
#include "../../../gpu/drm/mediatek/mtk_disp_recovery.h"
/* When a K10A panel is enabled, mtk_disp_recovery.c provides the real
 * g_esd_ctx. Only supply the fallback when no K10A panel config is set. */
#if !defined(CONFIG_DRM_PANEL_K10A_36_02_0A_DSC_VDO) && !defined(CONFIG_DRM_PANEL_K10A_42_02_0B_DSC_VDO)
struct mtk_drm_esd_ctx *g_esd_ctx;
EXPORT_SYMBOL(g_esd_ctx);
#endif
