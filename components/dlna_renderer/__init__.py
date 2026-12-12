import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import media_player
from esphome.const import CONF_ID
DEPENDENCIES = ['wifi', 'media_player']
ns = cg.esphome_ns.namespace('dlna_renderer')
Renderer = ns.class_('Renderer', cg.Component)
CONFIG_SCHEMA = cv.Schema({cv.GenerateID(): cv.declare_id(Renderer), cv.Required('media_player_id'): cv.use_id(media_player.MediaPlayer)}).extend(cv.COMPONENT_SCHEMA)
async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_player(await cg.get_variable(config['media_player_id'])))

    cg.add_build_flag("-Wl,--wrap=_ZN7esphome9i2s_audio19I2SAudioSpeakerBase22apply_software_volume_EPhj")
    cg.add_build_flag("-Wl,--wrap=_ZN7esphome9i2s_audio19I2SAudioSpeakerBase22apply_software_volume_EPhm")
