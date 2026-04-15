class ActionWringIntoMouthCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousRepeat(UATimeSpent.WRING);
    }
};

class ActionWringIntoMouth : ActionContinuousBase
{
    void ActionWringIntoMouth()
    {
        m_CallbackClass = ActionWringIntoMouthCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_WRING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH;
        m_Text = "Wring into Mouth";
    }

    override void CreateConditionComponents()
    {
        m_ConditionItem = new CCINonRuined();
        m_ConditionTarget = new CCTSelf();
    }

    override bool HasTarget()
    {
        return false;
    }

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!player)
            return false;

        if (player.IsInWater())
            return false;

        if (player.IsInVehicle())
            return false;

        if (player.IsSoundInsideBuilding())
            return false;

        // optional if you can access it cleanly later:
        // if (player.GetEnvironment().IsUnderRoof()) return false;    

        float rain = g_Game.GetWeather().GetRain().GetActual();
        if (rain <= 0.1)
            return false;

        Clothing clothing = Clothing.Cast(item);
        if (!clothing)
            return false;

        if (item.GetWet() < GameConstants.STATE_WET)
            return false;

        return true;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        PlayerBase player = action_data.m_Player;
        Clothing clothing = Clothing.Cast(action_data.m_MainItem);

        if (!player || !clothing)
            return;

        float wetness = clothing.GetWet();
        float newWet;
        float watermL;

        if (wetness >= GameConstants.STATE_DRENCHED)
        {
            newWet = Math.RandomFloat(GameConstants.STATE_SOAKING_WET, GameConstants.STATE_DRENCHED);
            watermL = 90;
        }
        else if (wetness >= GameConstants.STATE_SOAKING_WET)
        {
            newWet = Math.RandomFloat(GameConstants.STATE_WET, GameConstants.STATE_SOAKING_WET);
            watermL = 70;
        }
        else if (wetness >= GameConstants.STATE_WET)
        {
            newWet = Math.RandomFloat(GameConstants.STATE_DAMP, GameConstants.STATE_WET);
            watermL = 40;
        }
        else
        {
            return;
        }

        // 💧 give player water
        player.GetStatWater().Add(watermL)
   
        clothing.SetWet(newWet);
    }
};