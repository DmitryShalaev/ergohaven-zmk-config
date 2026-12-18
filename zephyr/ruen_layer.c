#define DT_DRV_COMPAT zmk_behavior_ruen_layer

#include <drivers/behavior.h>
#include <zmk/keymap.h>

struct ruen_layer_config {
    zmk_keymap_layer_id_t layer;
    struct zmk_behavior_binding host_macro;
};

static int select_layer(struct zmk_behavior_binding *binding, struct zmk_behavior_binding_event event) {
    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    const struct ruen_layer_config *cfg = dev->config;

    // An earlier symbol may still be in the output queue. Resolve subsequent
    // physical keys against the new layer now, even while Windows is busy.
    int err = zmk_keymap_layer_to(cfg->layer);
    if (err < 0) {
        return err;
    }

    return zmk_behavior_invoke_binding(&cfg->host_macro, event, true);
}

static int release_layer(struct zmk_behavior_binding *binding, struct zmk_behavior_binding_event event) {
    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    const struct ruen_layer_config *cfg = dev->config;
    return zmk_behavior_invoke_binding(&cfg->host_macro, event, false);
}

static const struct behavior_driver_api ruen_layer_api = {
    .binding_pressed = select_layer,
    .binding_released = release_layer,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .get_parameter_metadata = zmk_behavior_get_empty_param_metadata,
#endif
};

#define RUEN_LAYER(inst)                                                                           \
    BUILD_ASSERT(DT_INST_PROP_LEN(inst, bindings) == 1);                                         \
    static const struct ruen_layer_config config_##inst = {                                       \
        .layer = DT_INST_PROP(inst, layer),                                                      \
        .host_macro = ZMK_KEYMAP_EXTRACT_BINDING(0, DT_DRV_INST(inst)),                          \
    };                                                                                            \
    BEHAVIOR_DT_INST_DEFINE(inst, NULL, NULL, NULL, &config_##inst, POST_KERNEL,                  \
                            CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &ruen_layer_api);

DT_INST_FOREACH_STATUS_OKAY(RUEN_LAYER)
