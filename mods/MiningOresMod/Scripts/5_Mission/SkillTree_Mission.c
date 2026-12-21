// P:\MiningOresMod\Scripts\5_Mission\SkillTree_Mission.c
//
// Client side of the mission: receives skill data from the server and toggles the
// Skill Tree window with K. (All MissionGameplay hooks live in this one file.)
//
// NOTE: Zen's Skill Perk Tree (in MODS.md) opens with U, so K does not clash with it.

modded class MissionGameplay
{
    protected ref SkillTreeMenu m_SkillTreeMenu;

    override void OnInit()
    {
        super.OnInit();
        GetRPCManager().AddRPC(SkillManager.RPC_NAMESPACE, "SyncSkillData", this, SingleplayerExecutionType.Client);
    }

    override void OnUpdate(float timeslice)
    {
        super.OnUpdate(timeslice);

        if (!KeyState(KeyCode.KC_K))
            return;

        UIScriptedMenu current = GetGame().GetUIManager().GetMenu();

        // K toggles the window; ignored while any other menu (inventory, chat, ESC menu...) is open
        if (current == null)
        {
            ClearKey(KeyCode.KC_K);
            if (!m_SkillTreeMenu)
                m_SkillTreeMenu = new SkillTreeMenu;
            GetGame().GetUIManager().ShowScriptedMenu(m_SkillTreeMenu, null);
        }
        else if (current == m_SkillTreeMenu)
        {
            ClearKey(KeyCode.KC_K);
            m_SkillTreeMenu.Close();
        }
    }

    // Server -> client: latest level / XP / points / perks
    void SyncSkillData(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target)
    {
        if (type != CallType.Client)
            return;

        Param1<ref SkillPlayerData> params;
        if (!ctx.Read(params))
            return;

        SkillManager.SetClientData(params.param1);

        if (m_SkillTreeMenu && GetGame().GetUIManager().GetMenu() == m_SkillTreeMenu)
            m_SkillTreeMenu.Refresh();
    }
};
