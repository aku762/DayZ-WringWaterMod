class ActionWringIntoContainerCB : ActionContinuousBaseCB
{
    override void CreateActionComponent()
    {
        m_ActionData.m_ActionComponent = new CAContinuousRepeat(UATimeSpent.WRING);
    }
};

class ActionWringIntoContainer : ActionContinuousBase
{
    void ActionWringIntoContainer()
    {
        m_CallbackClass = ActionWringIntoContainerCB;
        m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_WRING;
        m_FullBody = true;
        m_StanceMask = DayZPlayerConstants.STANCEMASK_CROUCH;
        m_Text = "Wring into Container";
    }

    override void CreateConditionComponents()
    {
        m_ConditionItem = new CCINonRuined();
        m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
    }

    override bool HasTarget()
    {
        return true;
    }

    bool IsAllowedContainer(ItemBase container)
    {
        if (!container)
            return false;

        string typeName = container.GetType();

        if (typeName == "WaterBottle")
            return true;

        if (typeName == "GlassBottle")
            return true;

        if (typeName == "Canteen")
            return true;

        if (typeName == "Pot")
            return true;

        if (typeName == "CanisterGasoline")
            return true;

        if (typeName == "CarRadiator")
            return true;

        return false;
    }

    bool IsRadiator(ItemBase container)
    {
        return container && container.IsKindOf("CarRadiator");
    }    

    override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
    {
        if (!player)
            return false;

        if (player.IsInVehicle())
            return false;    

        if (player.IsInWater())
            return false;

        Clothing clothing = Clothing.Cast(item);
        if (!clothing)
            return false;

        if (item.GetWet() < GameConstants.STATE_WET)
            return false;

        Object targetObj = target.GetObject();
        if (!targetObj)
            return false;

        ItemBase container = ItemBase.Cast(targetObj);
        if (!container)
            return false;

        if (!IsAllowedContainer(container))
            return false;

        if (IsRadiator(container))
            m_Text = "Wring into Radiator";
        else
            m_Text = "Wring into Container";            

        return true;
    }

    override void OnFinishProgressServer(ActionData action_data)
    {
        Clothing clothing = Clothing.Cast(action_data.m_MainItem);
        ItemBase container = ItemBase.Cast(action_data.m_Target.GetObject());

        if (!clothing || !container)
            return;

        float wetness = clothing.GetWet();
        float newWet;
        float watermL;
        float choleraChance = 0.006;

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

        if (container.GetQuantityMax() > 0)
        {
            float freeSpace = container.GetQuantityMax() - container.GetQuantity();
            float amountToAdd = Math.Min(watermL, freeSpace);

            if (amountToAdd > 0)
            {
                container.SetLiquidType(LIQUID_WATER);
                container.AddQuantity(amountToAdd);

                // 0.6% cholera chance for non-radiator containers
                if (!IsRadiator(container))
                {
                    if (Math.RandomFloat01() < choleraChance)
                    {
                        container.InsertAgent(eAgents.CHOLERA, 1);
                    }
                }
            }
        }

        clothing.SetWet(newWet);
    }
};