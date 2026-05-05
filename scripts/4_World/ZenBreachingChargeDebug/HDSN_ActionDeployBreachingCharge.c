modded class HDSN_ActionDeployBreachingCharge : ActionContinuousBase
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{	
		if(!HDSN_DestructionManager.GetInstance().IsRaidingAllowed())
		{
			ZenFunctions.DebugMessage("IsRaidingAllowed");
			return false; 
		}
		
		if(!GetGame().IsClient())
		{
			return true; 
		}
		
		if(!player.IsPlacingLocal())
		{
			return false;
		}
		
		player.GetHologramLocal().SetActionDeployBreachingCharge(this);		
				
		HDSN_BreachingChargeBase charge = HDSN_BreachingChargeBase.Cast(item);
		if(charge)
		{
			raycastDistance = charge.GetPlacementDistance();	
		}						
	
		vector playerHeadPos;
		MiscGameplayFunctions.GetHeadBonePos(player, playerHeadPos);
		float cameraToPlayerDistance = vector.Distance(GetGame().GetCurrentCameraPosition(), playerHeadPos);
		vector startPosition = GetGame().GetCurrentCameraPosition();
		vector endPosition = startPosition + (GetGame().GetCurrentCameraDirection() * (raycastDistance + cameraToPlayerDistance));
		
		vector hitPosition; 
		vector hitDirection; 
		int hitComponent; 
		Object hitObject; 
		
		bool raycastHit = false;
		
		if(HDSN_BreachingChargeConfigManager.GetConfig().EnableExperimentalPlacing)
		{
			float dist2ndRC = HDSN_BreachingChargeConfigManager.GetConfig().ExperimentalPlacingRaycastDistance;
			raycastHit = HDSN_Functions.CustomRaycastExp(startPosition, endPosition, hitPosition, hitDirection, hitComponent, hitObject, player, player.GetHologramLocal().GetProjectionEntity(), dist2ndRC);
		}
		else 
		{
			raycastHit = HDSN_Functions.CustomRaycast(startPosition, endPosition, hitPosition, hitDirection, hitComponent, hitObject, player, player.GetHologramLocal().GetProjectionEntity());		
		}
		
		if(raycastHit)
		{		
			ZenFunctions.DebugMessage("Raycast hit!");

			if(hitObject)
			{
				//check if far enough away -> setting in the json
				vector positionPlayer = playerHeadPos;
				positionPlayer[1] = 1;
				
				vector posHit2D = hitPosition;
				posHit2D[1] = 1;
				
				float distanceHeadToHitSq = vector.DistanceSq(positionPlayer, posHit2D);
				float minDist = charge.GetMinPlacementDistance();


				ZenFunctions.DebugMessage("hitObject=" + hitObject.GetType());

				if (distanceHeadToHitSq < minDist * minDist)
				{
					ZenFunctions.DebugMessage("distanceHeadToHitSq < " + (minDist * minDist));
					return false;
				}
				
				//slight offset along the mesh-normal of the hit object -> charges tend to clip inside some models a tiny bit too much
				//this tries to prevent the charges from being completely hidden inside an object 
				hitPosition += hitDirection.Normalized() * GetOffsetDistance(hitObject, item, hitComponent); 
				
				int levelIndex = 0; 
				int wallIndex = 0;
				
				if(hitObject.GetType() == "Watchtower")
				{
					levelIndex = HDSN_DestructionManager.GetInstance().GetWatchtowerFloorIndex(hitObject, hitPosition);
					wallIndex = HDSN_DestructionManager.GetInstance().GetWatchtowerWallIndex(hitObject, hitPosition, levelIndex);	
				}
								
				if(HDSN_DestructionManager.GetInstance().IsChargeAllowed(hitObject, item, hitComponent, levelIndex, wallIndex))
				{
					bool isTargetValid = true; 	
													
					if(hitObject.GetType() == "Watchtower")
					{									
						if(HDSN_DestructionManager.GetInstance().IsWatchtowerWallBuildOnLevel(hitObject, levelIndex))
						{
							//Charge not in valid area or specified wall isn't build			
							if(wallIndex == -1 || !HDSN_DestructionManager.GetInstance().IsWallBuild(hitObject, levelIndex, wallIndex))
							{
								isTargetValid = false; 
							}
						}	
						else 
						{
							//Charge not in valid area or base on floor is not build		
							if(wallIndex == -1 || !HDSN_DestructionManager.GetInstance().IsWatchtowerBaseBuildOnLevel(hitObject, levelIndex))
							{
								isTargetValid = false; 
							}
							
							if(wallIndex > 0)
							{									
								if(!HDSN_DestructionManager.GetInstance().IsWallBuild(hitObject, levelIndex, wallIndex))
								{
									isTargetValid = false; 
								}
							}
						}																						
					}
											
					if(isTargetValid)
					{
						raycastTarget = hitObject; 
						HDSN_BreachingChargeBase.Cast(item).SetTarget(raycastTarget);
						actionText = GetCustomActionTextPlanting(raycastTarget.GetDisplayName(), item.GetDisplayName());
						contactPos = hitPosition;
						contactDir = hitDirection;
					
						string debugWallType = HDSN_DestructionManager.GetInstance().GetWallType(hitObject, levelIndex, wallIndex);
						string debugTierName = "NONE";

						HDSN_BreachingChargeConfigManager.GetInstance().FindTierNameByObjectName(debugWallType, debugTierName);

						ZenFunctions.DebugMessage("===> isTargetValid=true / type=" + debugWallType + " / tier=" + debugTierName);
					
						return true;
					}
					else 
					{
						ZenFunctions.DebugMessage("===> isTargetValid=false");
					}
				}	
				else
				{
					ZenFunctions.DebugMessage("CHARGE NOT ALLOWED! If CheckType class exists in your JSON, check tier id exists.");
				}
			}
		}
		else 
		{
			ZenFunctions.DebugMessage("No raycast hit");
		}
		
		contactPos = vector.Zero;
		contactDir = vector.Zero;
		
		raycastTarget = null; 
		HDSN_BreachingChargeBase.Cast(item).SetTarget(null);	
		actionText = "No target";	
		
		return false; 		 			
	}	
}