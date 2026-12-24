// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2023 FIXME
// Generated with linux-mdss-dsi-panel-driver-generator from vendor device tree:
//   Copyright (c) 2013, The Linux Foundation. All rights reserved. (FIXME)

#include <linux/backlight.h>
#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/sysfs.h>

#include <video/mipi_display.h>

#include <drm/display/drm_dsc.h>
#include <drm/display/drm_dsc_helper.h>
#include <drm/drm_connector.h>
#include <drm/drm_crtc.h>
#include <drm/drm_mipi_dsi.h>
#include <drm/drm_modes.h>
#include <drm/drm_panel.h>

struct k9a_36_02_0a_mp_dsc_mode {
	struct drm_display_mode mode;
	u8 frame_rate;
};

struct k9a_36_02_0a_mp_dsc {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct drm_connector *connector;
	struct drm_dsc_config dsc;
	struct gpio_desc *reset_gpio;
	unsigned int dynamic_fps;
	bool sleep_out;
};

#define K9A_36_02_0A_MP_DSC_MODE(vfp, fps)				\
	{								\
		.clock = (1080 + 124 + 8 + 8) *				\
			 (2400 + (vfp) + 4 + 8) * (fps) / 1000,		\
		.hdisplay = 1080,					\
		.hsync_start = 1080 + 124,				\
		.hsync_end = 1080 + 124 + 8,				\
		.htotal = 1080 + 124 + 8 + 8,				\
		.vdisplay = 2400,					\
		.vsync_start = 2400 + (vfp),				\
		.vsync_end = 2400 + (vfp) + 4,				\
		.vtotal = 2400 + (vfp) + 4 + 8,				\
		.width_mm = 68,						\
		.height_mm = 152,					\
	}

static const struct k9a_36_02_0a_mp_dsc_mode k9a_36_02_0a_mp_dsc_modes[] = {
	{ .mode = K9A_36_02_0A_MP_DSC_MODE(4, 90), .frame_rate = 0x01 },
	{ .mode = K9A_36_02_0A_MP_DSC_MODE(1212, 60), .frame_rate = 0x02 },
};

static inline
struct k9a_36_02_0a_mp_dsc *to_k9a_36_02_0a_mp_dsc(struct drm_panel *panel)
{
	return container_of(panel, struct k9a_36_02_0a_mp_dsc, panel);
}

static void k9a_36_02_0a_mp_dsc_reset(struct k9a_36_02_0a_mp_dsc *ctx)
{
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	usleep_range(11000, 12000);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	usleep_range(1000, 2000);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	usleep_range(11000, 12000);
}

static void k9a_36_02_0a_mp_dsc_on(struct mipi_dsi_multi_context *dsi_ctx,
				   u8 frame_rate)
{
	const u8 frame_rate_cmd[] = { 0x2f, frame_rate };

	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xf0, 0x55, 0xaa, 0x52, 0x08, 0x00);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xb2, 0x58);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x02);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xb2, 0x0c, 0x0c);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xbe, 0x0e, 0x0b, 0x14, 0x13);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x05);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xbe, 0x8a);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xc0, 0x66);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x08);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xb5, 0x32);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xf0, 0x55, 0xaa, 0x52, 0x08, 0x07);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xc0, 0x00, 0x02);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xf0, 0x55, 0xaa, 0x52, 0x08, 0x01);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xd1, 0x07, 0x00, 0x04);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x3b, 0x00, 0x10, 0x00, 0x30);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x90, 0x01);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x91,
				     0xab, 0x28, 0x00, 0x0c, 0xc2, 0x00, 0x03, 0x1c,
				     0x01, 0x7e, 0x00, 0x0f, 0x08, 0xbb, 0x04, 0x3d,
				     0x10, 0xf0);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x03, 0x01);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x51, 0x00, 0x00, 0x00, 0x00);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, MIPI_DCS_WRITE_CONTROL_DISPLAY, 0x20);
	mipi_dsi_dcs_set_tear_on_multi(dsi_ctx, MIPI_DSI_DCS_TEAR_MODE_VBLANK);
	mipi_dsi_dcs_set_column_address_multi(dsi_ctx, 0x0000, 0x0437);
	mipi_dsi_dcs_set_page_address_multi(dsi_ctx, 0x0000, 0x095f);
	mipi_dsi_dcs_write_buffer_multi(dsi_ctx, frame_rate_cmd,
					ARRAY_SIZE(frame_rate_cmd));
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xff, 0xaa, 0x55, 0xa5, 0x81);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x0f);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xfd, 0x01, 0x5a);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x04);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xfd, 0x5f);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x1a);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xfd, 0x5f);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, MIPI_DCS_WRITE_MEMORY_START);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xf0, 0x55, 0xaa, 0x52, 0x08, 0x00);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xca, 0x12, 0x00, 0x92, 0x02);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x02);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xec, 0x80, 0x10);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xf0, 0x55, 0xaa, 0x52, 0x08, 0x01);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xcd, 0x05, 0x31);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x10);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xd8, 0x0c);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xf0, 0x55, 0xaa, 0x52, 0x08, 0x05);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xb3, 0x86, 0x80);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xb5, 0x85, 0x81);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xb7, 0x85, 0x00, 0x00, 0x81);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xb8, 0x05, 0x00, 0x00, 0x81);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xec, 0x0d, 0x11);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x02);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xec,
				     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
				     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
				     0x00, 0x00);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xf0, 0x55, 0xaa, 0x52, 0x08, 0x01);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x01);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xd2, 0x01, 0x28, 0x33);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x06);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xd2, 0x00);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x0f);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xd2, 0x00);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0x6f, 0x09);
	mipi_dsi_dcs_write_seq_multi(dsi_ctx, 0xd2, 0x00);
	mipi_dsi_dcs_exit_sleep_mode_multi(dsi_ctx);
	mipi_dsi_msleep(dsi_ctx, 50);
	mipi_dsi_dcs_set_display_on_multi(dsi_ctx);
	mipi_dsi_usleep_range(dsi_ctx, 16000, 17000);
}

static void k9a_36_02_0a_mp_dsc_off(struct mipi_dsi_multi_context *dsi_ctx)
{
	mipi_dsi_dcs_set_display_off_multi(dsi_ctx);
	mipi_dsi_msleep(dsi_ctx, 20);
	mipi_dsi_dcs_enter_sleep_mode_multi(dsi_ctx);
	mipi_dsi_msleep(dsi_ctx, 80);
}

static const struct k9a_36_02_0a_mp_dsc_mode *
k9a_36_02_0a_mp_dsc_current_mode(struct k9a_36_02_0a_mp_dsc *ctx)
{
	struct drm_connector *connector = ctx->connector;
	struct drm_crtc_state *crtc_state;
	int i;

	if (!connector || !connector->state || !connector->state->crtc)
		return &k9a_36_02_0a_mp_dsc_modes[0];

	crtc_state = connector->state->crtc->state;

	for (i = 0; i < ARRAY_SIZE(k9a_36_02_0a_mp_dsc_modes); i++) {
		if (drm_mode_match(&crtc_state->mode,
				   &k9a_36_02_0a_mp_dsc_modes[i].mode,
				   DRM_MODE_MATCH_TIMINGS | DRM_MODE_MATCH_CLOCK))
			return &k9a_36_02_0a_mp_dsc_modes[i];
	}

	return &k9a_36_02_0a_mp_dsc_modes[0];
}

static int k9a_36_02_0a_mp_dsc_prepare(struct drm_panel *panel)
{
	struct k9a_36_02_0a_mp_dsc *ctx = to_k9a_36_02_0a_mp_dsc(panel);
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };
	const struct k9a_36_02_0a_mp_dsc_mode *mode;
	struct drm_dsc_picture_parameter_set pps;

	if (ctx->sleep_out) {
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		msleep(120);
	}
	k9a_36_02_0a_mp_dsc_reset(ctx);

	mode = k9a_36_02_0a_mp_dsc_current_mode(ctx);
	WRITE_ONCE(ctx->dynamic_fps, drm_mode_vrefresh(&mode->mode));
	k9a_36_02_0a_mp_dsc_on(&dsi_ctx, mode->frame_rate);
	ctx->sleep_out = true;

	drm_dsc_pps_payload_pack(&pps, &ctx->dsc);

	mipi_dsi_picture_parameter_set_multi(&dsi_ctx, &pps);
	mipi_dsi_compression_mode_multi(&dsi_ctx, true);
	mipi_dsi_msleep(&dsi_ctx, 28);

	if (dsi_ctx.accum_err)
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);

	return dsi_ctx.accum_err;
}

static int k9a_36_02_0a_mp_dsc_unprepare(struct drm_panel *panel)
{
	struct k9a_36_02_0a_mp_dsc *ctx = to_k9a_36_02_0a_mp_dsc(panel);
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	k9a_36_02_0a_mp_dsc_off(&dsi_ctx);
	if (!dsi_ctx.accum_err)
		ctx->sleep_out = false;

	gpiod_set_value_cansleep(ctx->reset_gpio, 1);

	return 0;
}

static int k9a_36_02_0a_mp_dsc_get_modes(struct drm_panel *panel,
					 struct drm_connector *connector)
{
	struct k9a_36_02_0a_mp_dsc *ctx = to_k9a_36_02_0a_mp_dsc(panel);
	struct drm_display_mode *mode;
	int i;

	for (i = 0; i < ARRAY_SIZE(k9a_36_02_0a_mp_dsc_modes); i++) {
		mode = drm_mode_duplicate(connector->dev,
					  &k9a_36_02_0a_mp_dsc_modes[i].mode);
		if (!mode)
			return -ENOMEM;

		drm_mode_set_name(mode);

		mode->type = DRM_MODE_TYPE_DRIVER;
		if (i == 0)
			mode->type |= DRM_MODE_TYPE_PREFERRED;
		drm_mode_probed_add(connector, mode);
	}

	connector->display_info.width_mm = k9a_36_02_0a_mp_dsc_modes[0].mode.width_mm;
	connector->display_info.height_mm = k9a_36_02_0a_mp_dsc_modes[0].mode.height_mm;
	ctx->connector = connector;

	return ARRAY_SIZE(k9a_36_02_0a_mp_dsc_modes);
}

static const struct drm_panel_funcs k9a_36_02_0a_mp_dsc_panel_funcs = {
	.prepare = k9a_36_02_0a_mp_dsc_prepare,
	.unprepare = k9a_36_02_0a_mp_dsc_unprepare,
	.get_modes = k9a_36_02_0a_mp_dsc_get_modes,
};

static int k9a_36_02_0a_mp_dsc_bl_update_status(struct backlight_device *bl)
{
	struct mipi_dsi_device *dsi = bl_get_data(bl);
	u16 brightness = backlight_get_brightness(bl);
	int ret;

	dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;

	ret = mipi_dsi_dcs_set_display_brightness_large(dsi, brightness);
	if (ret < 0)
		return ret;

	dsi->mode_flags |= MIPI_DSI_MODE_LPM;

	return 0;
}

static const struct backlight_ops k9a_36_02_0a_mp_dsc_bl_ops = {
	.update_status = k9a_36_02_0a_mp_dsc_bl_update_status,
};

static struct backlight_device *
k9a_36_02_0a_mp_dsc_create_backlight(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	const struct backlight_properties props = {
		.type = BACKLIGHT_RAW,
		.brightness = 2047,
		.max_brightness = 2047,
	};

	return devm_backlight_device_register(dev, dev_name(dev), dev, dsi,
					      &k9a_36_02_0a_mp_dsc_bl_ops, &props);
}

static int k9a_36_02_0a_mp_dsc_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct k9a_36_02_0a_mp_dsc *ctx;
	int ret;

	ctx = devm_drm_panel_alloc(dev, struct k9a_36_02_0a_mp_dsc, panel,
				   &k9a_36_02_0a_mp_dsc_panel_funcs,
				   DRM_MODE_CONNECTOR_DSI);
	if (IS_ERR(ctx))
		return PTR_ERR(ctx);

	ctx->reset_gpio = devm_gpiod_get(dev, "reset", GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->reset_gpio))
		return dev_err_probe(dev, PTR_ERR(ctx->reset_gpio),
				     "Failed to get reset-gpios\n");

	ctx->dsi = dsi;
	ctx->dynamic_fps = drm_mode_vrefresh(&k9a_36_02_0a_mp_dsc_modes[0].mode);
	ctx->sleep_out = true;
	mipi_dsi_set_drvdata(dsi, ctx);

	dsi->lanes = 4;
	dsi->format = MIPI_DSI_FMT_RGB888;
	dsi->mode_flags = MIPI_DSI_MODE_VIDEO_BURST |
			  MIPI_DSI_CLOCK_NON_CONTINUOUS | MIPI_DSI_MODE_LPM;

	ctx->panel.prepare_prev_first = true;

	ctx->panel.backlight = k9a_36_02_0a_mp_dsc_create_backlight(dsi);
	if (IS_ERR(ctx->panel.backlight))
		return dev_err_probe(dev, PTR_ERR(ctx->panel.backlight),
				     "Failed to create backlight\n");

	drm_panel_add(&ctx->panel);

	/* This panel only supports DSC; unconditionally enable it */
	dsi->dsc = &ctx->dsc;

	ctx->dsc.dsc_version_major = 1;
	ctx->dsc.dsc_version_minor = 1;

	/* TODO: Pass slice_per_pkt = 1 */
	ctx->dsc.slice_height = 12;
	ctx->dsc.slice_width = 1080;
	/*
	 * TODO: hdisplay should be read from the selected mode once
	 * it is passed back to drm_panel (in prepare?)
	 */
	WARN_ON(1080 % ctx->dsc.slice_width);
	ctx->dsc.slice_count = 1080 / ctx->dsc.slice_width;
	ctx->dsc.bits_per_component = 10;
	ctx->dsc.bits_per_pixel = 8 << 4; /* 4 fractional bits */
	ctx->dsc.block_pred_enable = true;

	ret = mipi_dsi_attach(dsi);
	if (ret < 0) {
		dev_err(dev, "Failed to attach to DSI host: %d\n", ret);
		drm_panel_remove(&ctx->panel);
		return ret;
	}

	return 0;
}

static void k9a_36_02_0a_mp_dsc_remove(struct mipi_dsi_device *dsi)
{
	struct k9a_36_02_0a_mp_dsc *ctx = mipi_dsi_get_drvdata(dsi);
	int ret;

	ret = mipi_dsi_detach(dsi);
	if (ret < 0)
		dev_err(&dsi->dev, "Failed to detach from DSI host: %d\n", ret);

	drm_panel_remove(&ctx->panel);
}

static const struct of_device_id k9a_36_02_0a_mp_dsc_of_match[] = {
	{ .compatible = "mdss,k9a-36-02-0a-mp-dsc" }, // FIXME
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, k9a_36_02_0a_mp_dsc_of_match);

static ssize_t dynamic_fps_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct k9a_36_02_0a_mp_dsc *ctx = dev_get_drvdata(dev);

	return sysfs_emit(buf, "%u\n", READ_ONCE(ctx->dynamic_fps));
}
static DEVICE_ATTR_RO(dynamic_fps);

static struct attribute *k9a_36_02_0a_mp_dsc_attrs[] = {
	&dev_attr_dynamic_fps.attr,
	NULL
};
ATTRIBUTE_GROUPS(k9a_36_02_0a_mp_dsc);

static struct mipi_dsi_driver k9a_36_02_0a_mp_dsc_driver = {
	.probe = k9a_36_02_0a_mp_dsc_probe,
	.remove = k9a_36_02_0a_mp_dsc_remove,
	.driver = {
		.name = "panel-k9a-36-02-0a-mp-dsc",
		.of_match_table = k9a_36_02_0a_mp_dsc_of_match,
		.dev_groups = k9a_36_02_0a_mp_dsc_groups,
	},
};
module_mipi_dsi_driver(k9a_36_02_0a_mp_dsc_driver);

MODULE_AUTHOR("linux-mdss-dsi-panel-driver-generator <fix@me>"); // FIXME
MODULE_DESCRIPTION("DRM driver for xiaomi 36 02 0a mp cmd mode dsc dsi panel");
MODULE_LICENSE("GPL");
