#pragma once

#include "NativeGameplayTags.h"

namespace GameItems
{
	namespace Tools
	{
		namespace CustomizableTools
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Flashlight)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tetherer)
		}
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Flare)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Beacon)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SonicTuner)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(MotionTracker)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Builder)
	}
	namespace Resources
	{
		namespace Mineral
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cobalt)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Emerald)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Gold)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Manganese)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Diamond)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ruby)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Alluminum)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Gallium)
		}
		namespace Biological
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(FlashBulb)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ghostcap)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Moonshade)
		}
	}
	namespace Materials
	{
		namespace Basic
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Steel)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Glass)
		}
		namespace Advanced
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Aerogel)
		}
		namespace Electronic
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(SolarBoard)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Microchip)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Capacitor)
		}
	}
	namespace Consumables
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Bocknut)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Medkit)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Water)
	}
	namespace Attachments
	{
		namespace Sunsuit
		{
			namespace Helmet
			{
				namespace Reinforced
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(ReinforcedGlass1)
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(ReinforcedGlass2)
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(ReinforcedGlass3)
				}
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(NightVision)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(SonicHelmet)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(GasFilter)
			}
			namespace Torso
			{
				namespace Plating
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Plating1)
	                UE_DECLARE_GAMEPLAY_TAG_EXTERN(Plating2)
	                UE_DECLARE_GAMEPLAY_TAG_EXTERN(Plating3)	
				}
				namespace Storage
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Storage1)
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Storage2)
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Storage3)
				}
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Wingsuit)
			}
			namespace Arm
			{
				namespace EnergyConserver
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(EnergyConserver1)
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(EnergyConserver2)	
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(EnergyConserver3)	
				}
				namespace LCVG
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(LCVG1)
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(LCVG2)	
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(LCVG3)	
				}
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(ArmLights)	
			}
			namespace Boots
			{
				namespace Exoskeleton
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Exoskeleton1)
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Exoskeleton2)
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Exoskeleton3)	
				}
				namespace Propulsion
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Propulsion1)
            		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Propulsion2)		
				}
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stealth)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(LongFall)
			}
		}
		namespace Ship
		{
			namespace Power
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(PowerConserver)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(ReserveEnergy)
			}
			namespace Shield
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(StasisField)
			}
			namespace Engine
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Overdrive)
			}
			
		}
		namespace Flashlight
		{
			namespace Power
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Power1)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Power2)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Power3)
			}
			namespace Radius
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Radius1)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Radius2)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Radius3)
			}
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(UVMode)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(StunMode)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(FuelMaximizer)
		}
		namespace Tetherer
		{
			namespace Range
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Range1)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Range2)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Range3)
			}
			namespace Speed
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Speed1)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Speed2)
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Speed3)
			}
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Grabber)
		}
	}
}

