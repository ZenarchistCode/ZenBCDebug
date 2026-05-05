modded class HDSN_DestructionManager
{
	override bool IsChargeAllowed(Object target, Object charge, int contactComponent = 0, int level = 0, int wall = 0)
	{			
		string type = ""; 
		
		if(target.GetType() == "Fence")
		{
			//Prevents placement on barbed  wire 
			if(contactComponent == 16 || contactComponent == 21)
			{
				return false;
			}
		}
		
		if(target.GetType() == "Watchtower") 
		{
			if(contactComponent == 17 || contactComponent == 63)
			{
				return false;
			}
		}

		type = GetWallType(target, level, wall);

		ZenFunctions.DebugMessage("Check type=" + type);

		//Print("[Breaching Charge Debug]	Json Wall Type => " + type);
		HDSN_TierParams tierParams;
		if(GetConfigManagerInstance().FindTierParamsByObjectName(type, tierParams))
		{	
			if(tierParams.IsChargeTypeAllowed(charge.GetType()))
			{
				return true;
			}
			else
			{
				ZenFunctions.DebugMessage("IsChargeTypeAllowed " + charge.GetType() + " failed check");
			}
		}
		else
		{
			ZenFunctions.DebugMessage("FindTierParamsByObjectName failed check - missing tier config?");
		}
		
		return false;
	}
}