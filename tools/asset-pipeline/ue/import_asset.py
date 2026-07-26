import sys
import unreal

TEAM_COLORS = {
    'ally': unreal.LinearColor(0.160784, 0.713725, 0.690196, 1.0),
    'enemy': unreal.LinearColor(0.909804, 0.352941, 0.227451, 1.0),
    'boss': unreal.LinearColor(0.556863, 0.309804, 0.752941, 1.0),
}
PARAMETER_NAME = 'TeamColor'

def argument(name):
    prefix = '-' + name + '='
    value = next((item[len(prefix):] for item in sys.argv if item.startswith(prefix)), None)
    if not value:
        raise RuntimeError('Missing command-line argument ' + prefix)
    return value

source = argument('AssetPipelineInput')
destination = argument('AssetPipelineDestination')
material_path = argument('AssetPipelineMaterial')
team = argument('AssetPipelineTeam')
if team not in TEAM_COLORS:
    raise RuntimeError('Unknown team: ' + team)

task = unreal.AssetImportTask()
task.filename = source
task.destination_path = destination
task.automated = True
task.replace_existing = True
task.save = True
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
base_material = unreal.load_asset(material_path)
if not base_material:
    raise RuntimeError('Unified material does not exist: ' + material_path)
asset_name = source.rsplit('/', 1)[-1].rsplit('\\', 1)[-1].rsplit('.', 1)[0]
mi_path = destination + '/' + asset_name + '_MI'
mi = unreal.load_asset(mi_path)
if not mi:
    factory = unreal.MaterialInstanceConstantFactoryNew()
    factory.initial_parent = base_material
    mi = unreal.AssetToolsHelpers.get_asset_tools().create_asset(asset_name + '_MI', destination, unreal.MaterialInstanceConstant, factory)
unreal.MaterialEditingLibrary.set_material_instance_vector_parameter_value(mi, PARAMETER_NAME, TEAM_COLORS[team])
unreal.EditorAssetLibrary.save_loaded_asset(mi)
unreal.log('Asset pipeline imported {} and created {}'.format(source, mi.get_path_name()))
