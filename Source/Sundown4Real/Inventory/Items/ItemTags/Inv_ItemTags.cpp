#include "Inv_ItemTags.h"

namespace GameItems
{
	namespace Tools
	{
		namespace CustomizableTools
		{
			UE_DEFINE_GAMEPLAY_TAG(Flashlight, "GameItems.Tools.CustomizableTools.Flashlight")
			UE_DEFINE_GAMEPLAY_TAG(Tetherer, "GameItems.Tools.CustomizableTools.Tetherer")
		}
		UE_DEFINE_GAMEPLAY_TAG(Flare, "GameItems.Tools.Flare")
		UE_DEFINE_GAMEPLAY_TAG(Beacon, "GameItems.Tools.Beacon")
		UE_DEFINE_GAMEPLAY_TAG(SonicTuner, "GameItems.Tools.SonicTuner")
		UE_DEFINE_GAMEPLAY_TAG(MotionTracker, "GameItems.Tools.MotionTracker")
		UE_DEFINE_GAMEPLAY_TAG(Builder, "GameItems.Tools.Builder")
	}
	namespace Resources
	{
		namespace Mineral
		{
			UE_DEFINE_GAMEPLAY_TAG(Cobalt, "GameItems.Resources.Mineral.Cobalt")
			UE_DEFINE_GAMEPLAY_TAG(Emerald, "GameItems.Resources.Mineral.Emerald")
			UE_DEFINE_GAMEPLAY_TAG(Gold, "GameItems.Resources.Mineral.Gold")
			UE_DEFINE_GAMEPLAY_TAG(Manganese, "GameItems.Resources.Mineral.Manganese")
			UE_DEFINE_GAMEPLAY_TAG(Diamond, "GameItems.Resources.Mineral.Diamond")
			UE_DEFINE_GAMEPLAY_TAG(Ruby, "GameItems.Resources.Mineral.Ruby")
			UE_DEFINE_GAMEPLAY_TAG(Alluminum, "GameItems.Resources.Mineral.Alluminum")
			UE_DEFINE_GAMEPLAY_TAG(Gallium, "GameItems.Resources.Mineral.Gallium")
		}
		namespace Biological
		{
			UE_DEFINE_GAMEPLAY_TAG(FlashBulb, "GameItems.Resources.Biological.Flashbulb")
			UE_DEFINE_GAMEPLAY_TAG(Ghostcap, "GameItems.Resources.Biological.Ghostcap")
			UE_DEFINE_GAMEPLAY_TAG(Moonshade, "GameItems.Resources.Biological.Moonshade")
		}
	}
	namespace Materials
	{
		namespace Basic
		{
			UE_DEFINE_GAMEPLAY_TAG(Steel, "GameItems.Materials.Basic.Steel")
			UE_DEFINE_GAMEPLAY_TAG(Glass, "GameItems.Materials.Basic.Glass")
		}
		namespace Advanced
		{
			UE_DEFINE_GAMEPLAY_TAG(Aerogel, "GameItems.Materials.Advanced.Aerogel")
		}
		namespace Electronic
		{
			UE_DEFINE_GAMEPLAY_TAG(SolarBoard, "GameItems.Materials.Electronic.SolarBoard")
			UE_DEFINE_GAMEPLAY_TAG(Microchip, "GameItems.Materials.Electronic.Microchip")
			UE_DEFINE_GAMEPLAY_TAG(Capacitor, "GameItems.Materials.Electronic.Capacitor")
		}
	}
	namespace Consumables
	{
		UE_DEFINE_GAMEPLAY_TAG(Bocknut, "GameItems.Consumables.Bocknut")
		UE_DEFINE_GAMEPLAY_TAG(Medkit, "GameItems.Consumables.Medkit")
		UE_DEFINE_GAMEPLAY_TAG(Water, "GameItems.Consumables.Water")
	}
	namespace Attachments
	{
		namespace Sunsuit
		{
			namespace Helmet
			{
				namespace Reinforced
				{
					UE_DEFINE_GAMEPLAY_TAG(ReinforcedGlass1, "GameItems.Attachments.Sunsuit.Helmet.Reinforced.1")
					UE_DEFINE_GAMEPLAY_TAG(ReinforcedGlass2, "GameItems.Attachments.Sunsuit.Helmet.Reinforced.2")
					UE_DEFINE_GAMEPLAY_TAG(ReinforcedGlass3, "GameItems.Attachments.Sunsuit.Helmet.Reinforced.3")
				}
				UE_DEFINE_GAMEPLAY_TAG(NightVision, "GameItems.Attachments.Sunsuit.Helmet.NightVision")
				UE_DEFINE_GAMEPLAY_TAG(SonicHelmet, "GameItems.Attachments.Sunsuit.Helmet.SonicHelmet")
				UE_DEFINE_GAMEPLAY_TAG(GasFilter, "GameItems.Attachments.Sunsuit.Helmet.GasFilter")
			}
			namespace Torso
			{
				namespace Plating
				{
					UE_DEFINE_GAMEPLAY_TAG(Plating1, "GameItems.Attachments.Sunsuit.Torso.Plating.1")
	                UE_DEFINE_GAMEPLAY_TAG(Plating2, "GameItems.Attachments.Sunsuit.Torso.Plating.2")
	                UE_DEFINE_GAMEPLAY_TAG(Plating3, "GameItems.Attachments.Sunsuit.Torso.Plating.3")	
				}
				namespace Storage
				{
					UE_DEFINE_GAMEPLAY_TAG(Storage1, "GameItems.Attachments.Sunsuit.Torso.Storage.1")
					UE_DEFINE_GAMEPLAY_TAG(Storage2, "GameItems.Attachments.Sunsuit.Torso.Storage.2")
					UE_DEFINE_GAMEPLAY_TAG(Storage3, "GameItems.Attachments.Sunsuit.Torso.Storage.3")
				}
				UE_DEFINE_GAMEPLAY_TAG(Wingsuit, "GameItems.Attachments.Sunsuit.Torso.Wingsuit")
			}
			namespace Arm
			{
				namespace EnergyConserver
				{
					UE_DEFINE_GAMEPLAY_TAG(EnergyConserver1, "GameItems.Attachments.Sunsuit.Arm.EnergyConserver.1")
					UE_DEFINE_GAMEPLAY_TAG(EnergyConserver2, "GameItems.Attachments.Sunsuit.Arm.EnergyConserver.2")	
					UE_DEFINE_GAMEPLAY_TAG(EnergyConserver3, "GameItems.Attachments.Sunsuit.Arm.EnergyConserver.3")	
				}
				namespace LCVG
				{
					UE_DEFINE_GAMEPLAY_TAG(LCVG1, "GameItems.Attachments.Sunsuit.Arm.LCVG.1")
					UE_DEFINE_GAMEPLAY_TAG(LCVG2, "GameItems.Attachments.Sunsuit.Arm.LCVG.2")	
					UE_DEFINE_GAMEPLAY_TAG(LCVG3, "GameItems.Attachments.Sunsuit.Arm.LCVG.3")	
				}
				UE_DEFINE_GAMEPLAY_TAG(ArmLights, "GameItems.Attachments.Sunsuit.Arm.ArmLights")	
			}
			namespace Boots
			{
				namespace Exoskeleton
				{
					UE_DEFINE_GAMEPLAY_TAG(Exoskeleton1, "GameItems.Attachments.Sunsuit.Boots.Exoskeleton.1")
					UE_DEFINE_GAMEPLAY_TAG(Exoskeleton2, "GameItems.Attachments.Sunsuit.Boots.Exoskeleton.2")
					UE_DEFINE_GAMEPLAY_TAG(Exoskeleton3, "GameItems.Attachments.Sunsuit.Boots.Exoskeleton.3")	
				}
				namespace Propulsion
				{
					UE_DEFINE_GAMEPLAY_TAG(Propulsion1, "GameItems.Attachments.Sunsuit.Boots.Propulsion.1")
            		UE_DEFINE_GAMEPLAY_TAG(Propulsion2, "GameItems.Attachments.Sunsuit.Boots.Propulsion.2")		
				}
				UE_DEFINE_GAMEPLAY_TAG(Stealth, "GameItems.Attachments.Sunsuit.Boots.Stealth")
				UE_DEFINE_GAMEPLAY_TAG(LongFall, "GameItems.Attachments.Sunsuit.Boots.LongFall")
			}
		}
		namespace Ship
		{
			namespace Power
			{
				UE_DEFINE_GAMEPLAY_TAG(PowerConserver, "GameItems.Attachments.Ship.Power.PowerConserver")
				UE_DEFINE_GAMEPLAY_TAG(ReserveEnergy, "GameItems.Attachments.Ship.Power.ReserveEnergy")
			}
			namespace Shield
			{
				UE_DEFINE_GAMEPLAY_TAG(StasisField, "GameItems.Attachments.Ship.Shield.StasisField")
			}
			namespace Engine
			{
				UE_DEFINE_GAMEPLAY_TAG(Overdrive, "GameItems.Attachments.Ship.Engine.Overdrive")
			}
			
		}
		namespace Flashlight
		{
			namespace Power
			{
				UE_DEFINE_GAMEPLAY_TAG(Power1, "GameItems.Attachments.Flashlight.Power.1")
				UE_DEFINE_GAMEPLAY_TAG(Power2, "GameItems.Attachments.Flashlight.Power.2")
				UE_DEFINE_GAMEPLAY_TAG(Power3, "GameItems.Attachments.Flashlight.Power.3")
			}
			namespace Radius
			{
				UE_DEFINE_GAMEPLAY_TAG(Radius1, "GameItems.Attachments.Flashlight.Radius.1")
				UE_DEFINE_GAMEPLAY_TAG(Radius2, "GameItems.Attachments.Flashlight.Radius.2")
				UE_DEFINE_GAMEPLAY_TAG(Radius3, "GameItems.Attachments.Flashlight.Radius.3")
			}
			UE_DEFINE_GAMEPLAY_TAG(UVMode, "GameItems.Attachments.Flashlight.UVMode")
			UE_DEFINE_GAMEPLAY_TAG(StunMode, "GameItems.Attachments.Flashlight.StunMode")
			UE_DEFINE_GAMEPLAY_TAG(FuelMaximizer, "GameItems.Attachments.Flashlight.FuelMaximizer")
		}
		namespace Tetherer
		{
			namespace Range
			{
				UE_DEFINE_GAMEPLAY_TAG(Range1, "GameItems.Attachments.Tetherer.Range.1")
				UE_DEFINE_GAMEPLAY_TAG(Range2, "GameItems.Attachments.Tetherer.Range.2")
				UE_DEFINE_GAMEPLAY_TAG(Range3, "GameItems.Attachments.Tetherer.Range.3")
			}
			namespace Speed
			{
				UE_DEFINE_GAMEPLAY_TAG(Speed1, "GameItems.Attachments.Tetherer.Speed.1")
				UE_DEFINE_GAMEPLAY_TAG(Speed2, "GameItems.Attachments.Tetherer.Speed.2")
				UE_DEFINE_GAMEPLAY_TAG(Speed3, "GameItems.Attachments.Tetherer.Speed.3")
			}
			UE_DEFINE_GAMEPLAY_TAG(Grabber, "GameItems.Attachments.Tetherer.Grabber")
		}
	}
}

