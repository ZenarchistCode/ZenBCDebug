modded class HDSN_BreachingChargeConfigManager
{
	override bool FindTierParamsByObjectName(string objectname, out HDSN_TierParams params)
	{
		string tierName; 

		ZenFunctions.DebugMessage("FindTierParamsByObjectName=" + objectname);
		
		if(FindTierNameByObjectName(objectname, tierName))
		{	
			if(FindTierParams(tierName, params))
			{			
				return true;
			}
		}
		
		return false;
	}
}