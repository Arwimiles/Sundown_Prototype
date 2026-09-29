#pragma once

#include "NativeGameplayTags.h"

namespace Databank
{
	namespace Blueprints
	{
		namespace Equipment
        {
        	namespace Tools
        	{
        		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Flashlight)
        	}
    
        	namespace Suit
        	{
		        namespace Helmet
		        {
		        	UE_DECLARE_GAMEPLAY_TAG_EXTERN(NightVisionHelmet)
		        }

		        namespace Boots
		        {
		        	UE_DECLARE_GAMEPLAY_TAG_EXTERN(PropulsionBoots)
		        }

		        namespace Arms
		        {
		        	UE_DECLARE_GAMEPLAY_TAG_EXTERN(ArmLights)
		        }

		        namespace Torso
		        {
		        	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Wingsuit)
		        }
        		
        	}
        }
		namespace SkyportPieces
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(DockingPlatform)
		}
	}
	namespace Lifeforms
	{
		namespace Fauna
		{
			namespace Terrestrial
			{
				namespace HerbivoresSmall
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(SkySkater)
				}
				
				namespace HerbivoresLarge
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Paramammoth)
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shroudwheel)
				}
				
				namespace CarnivoresSmall
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(TripFrog)
				}
				
				namespace CarnivoresLarge
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(BloodRoller)
				}
				
			}
			
			namespace Aerial
			{
				namespace KinetotrophicSailors
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(KinetotrophicSailorsPlaceholder)
				}

				namespace MembrousFloaters
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(MembrousFloaterPlaceholder)
				}

				namespace SkyBeasts
				{
					UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stormworm)
				}
			}
		}
		namespace Flora
		{
			namespace SessileKinetotrophs
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(Windmill)
			}

			namespace InfraredPhotosynthesizers
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(InfraredPhotosynthesizerPlaceholder)
			}

			namespace Skrill
			{
				UE_DECLARE_GAMEPLAY_TAG_EXTERN(SkrillPlaceholder)
			}
		}
	}
}