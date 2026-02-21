// SPDX-License-Identifier: GPL-2.0

#include <linux/cgroup.h>
#include <linux/errno.h>
#include <linux/slab.h>

static struct cgroup_subsys_state root_schedtune;

static struct cgroup_subsys_state *
schedtune_css_alloc(struct cgroup_subsys_state *parent_css)
{
	struct cgroup_subsys_state *css;

	if (!parent_css)
		return &root_schedtune;

	css = kzalloc(sizeof(*css), GFP_KERNEL);
	if (!css)
		return ERR_PTR(-ENOMEM);

	return css;
}

static void schedtune_css_free(struct cgroup_subsys_state *css)
{
	if (css != &root_schedtune)
		kfree(css);
}

static s64 schedtune_boost_read(struct cgroup_subsys_state *css,
				struct cftype *cft)
{
	return 0;
}

static int schedtune_boost_write(struct cgroup_subsys_state *css,
				 struct cftype *cft, s64 boost)
{
	if (boost < -100 || boost > 100)
		return -EINVAL;

	return 0;
}

static u64 schedtune_prefer_idle_read(struct cgroup_subsys_state *css,
				      struct cftype *cft)
{
	return 0;
}

static int schedtune_prefer_idle_write(struct cgroup_subsys_state *css,
				       struct cftype *cft, u64 prefer_idle)
{
	if (prefer_idle > 1)
		return -EINVAL;

	return 0;
}

static struct cftype schedtune_files[] = {
	{
		.name = "boost",
		.read_s64 = schedtune_boost_read,
		.write_s64 = schedtune_boost_write,
	},
	{
		.name = "prefer_idle",
		.read_u64 = schedtune_prefer_idle_read,
		.write_u64 = schedtune_prefer_idle_write,
	},
	{ }
};

/* Legacy Android profiles keep their paths; UClamp owns scheduler policy. */
struct cgroup_subsys schedtune_cgrp_subsys = {
	.css_alloc	= schedtune_css_alloc,
	.css_free	= schedtune_css_free,
	.legacy_cftypes	= schedtune_files,
	.early_init	= 1,
};
