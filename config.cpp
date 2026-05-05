class CfgPatches
{
    class ZenBreachingChargeDebug
    {
        requiredAddons[]=
		{
			"DZ_Data",
			"DZ_Scripts",
			
			"ZenModCore",
			"HDSN_BreachingCharge"
		};
    };
};

class CfgMods
{
    class ZenBreachingChargeDebug
    {
        name = "ZenBreachingChargeDebug";
        type = "mod";
        author = "Zenarchist";
        dependencies[]={ "Mission" };
        class defs
        {
			class worldScriptModule
			{
				value = "";
				files[] =
				{
					"ZenBreachingChargeDebug/scripts/4_World"
				};
			};
        };
    };
};