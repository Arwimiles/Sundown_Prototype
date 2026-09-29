#include "DatabankTags.h"

namespace Databank
{
	namespace Blueprints
	{
		namespace Equipment
		{
			namespace Tools
			{
				UE_DEFINE_GAMEPLAY_TAG(Flashlight, "Databank.Blueprints.Equipment.Tools.Flashlight")
			}
    
			namespace Suit
			{
				namespace Helmet
				{
					UE_DEFINE_GAMEPLAY_TAG(NightVisionHelmet, "Databank.Blueprints.Equipment.Suit.Helmet.NightVisionHelmet")
				}

				namespace Boots
				{
					UE_DEFINE_GAMEPLAY_TAG(PropulsionBoots, "Databank.Blueprints.Equipment.Suit.Boots.PropulsionBoots")
				}

				namespace Arms
				{
					UE_DEFINE_GAMEPLAY_TAG(ArmLights, "Databank.Blueprints.Equipment.Suit.Arms.ArmLights")
				}

				namespace Torso
				{
					UE_DEFINE_GAMEPLAY_TAG(Wingsuit, "Databank.Blueprints.Equipment.Suit.Torso.Wingsuit")
				}
        		
			}
		}
		namespace SkyportPieces
		{
			UE_DEFINE_GAMEPLAY_TAG(DockingPlatform, "Databank.Blueprints.SkyportPieces.DockingPlatform")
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
					UE_DEFINE_GAMEPLAY_TAG(SkySkater, "Databank.Lifeforms.Fauna.Terrestrial.HerbivoresSmall.SkySkater")
				}
				
				namespace HerbivoresLarge
				{
					UE_DEFINE_GAMEPLAY_TAG(Paramammoth, "Databank.Lifeforms.Fauna.Terrestrial.HerbivoresLarge.Paramammoth")
					UE_DEFINE_GAMEPLAY_TAG(Shroudwheel, "Databank.Lifeforms.Fauna.Terrestrial.HerbivoresLarge.Shroudwheel")
				}
				
				namespace CarnivoresSmall
				{
					UE_DEFINE_GAMEPLAY_TAG(TripFrog, "Databank.Lifeforms.Fauna.Terrestrial.CarnivoresSmall.TripFrog")
				}
				
				namespace CarnivoresLarge
				{
					UE_DEFINE_GAMEPLAY_TAG(BloodRoller, "Databank.Lifeforms.Fauna.Terrestrial.CarnivoresLarge.BloodRoller")
				}
			}
			
			namespace Aerial
			{
				namespace KinetotrophicSailors
				{
					UE_DEFINE_GAMEPLAY_TAG(KinetotrophicSailorsPlaceholder, "Databank.Lifeforms.Fauna.Aerial.KinetotrophicSailors.KinetotrophicSailorsPlaceholder")
				}

				namespace MembrousFloaters
				{
					UE_DEFINE_GAMEPLAY_TAG(MembrousFloaterPlaceholder, "Databank.Lifeforms.Fauna.Aerial.MembrousFloaters.MembrousFloaterPlaceholder")
				}

				namespace SkyBeasts
				{
					UE_DEFINE_GAMEPLAY_TAG(Stormworm, "Databank.Lifeforms.Fauna.Aerial.SkyBeasts.Stormworm")
				}
			}
		}
		namespace Flora
		{
			namespace SessileKinetotrophs
			{
				UE_DEFINE_GAMEPLAY_TAG(Windmill, "Databank.Lifeforms.Flora.SessileKinetotrophs.Windmill")
			}

			namespace InfraredPhotosynthesizers
			{
				UE_DEFINE_GAMEPLAY_TAG(InfraredPhotosynthesizerPlaceholder, "Databank.Lifeforms.Flora.InfraredPhotosynthesizers.InfraredPhotosynthesizerPlaceholder")
			}

			namespace Skrill
			{
				UE_DEFINE_GAMEPLAY_TAG(SkrillPlaceholder, "Databank.Lifeforms.Flora.Skrill.SkrillPlaceholder")
			}
		}
	}
}