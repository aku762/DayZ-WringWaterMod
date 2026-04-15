class CfgPatches
{
    class WringWaterMod
    {
        units[] = {};
        weapons[] = {};
        requiredVersion = 0.1;
        requiredAddons[] = { "DZ_Data" };
    };
};

class CfgMods
{
    class WringWaterMod
    {
        dir = "WringWaterMod";
        name = "Wring Water Mod";
        type = "mod";
        dependencies[] = { "World" };

        class defs
        {
            class worldScriptModule
            {
                value = "";
                files[] = { "WringWaterMod/Scripts/4_World" };
            };
        };
    };
};