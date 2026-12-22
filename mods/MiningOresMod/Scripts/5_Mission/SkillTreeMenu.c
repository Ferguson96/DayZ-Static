// P:\MiningOresMod\Scripts\5_Mission\SkillTreeMenu.c
//
// Skill Tree window (press K). Shows skill levels / XP / points and one UNLOCK button per perk.
// Data comes from the server through the same "SyncSkillData" RPC the rest of the
// skill system uses (SkillManager.GetClientData()).

class SkillTreeMenu : UIScriptedMenu
{
    // Order must match PerkText_1..8 / BtnPerk_1..8 in SkillTree.layout.
    // These IDs are exactly the ones the gameplay scripts check with SkillManager.HasPerk().
    static const int PERK_COUNT = 8;

    protected TextWidget m_PointsText;
    protected TextWidget m_SkillsText;
    protected TextWidget m_SkillsText2;
    protected ButtonWidget m_BtnClose;
    protected ref array<ButtonWidget> m_PerkButtons;
    protected ref array<string> m_PerkIds;
    protected bool m_IsInputActive;

    void SkillTreeMenu()
    {
        m_PerkButtons = new array<ButtonWidget>;
        m_PerkIds = new array<string>;
        m_PerkIds.Insert("mining_efficiency");
        m_PerkIds.Insert("mining_yield");
        m_PerkIds.Insert("smithing_master");
        m_PerkIds.Insert("gunsmith_bulk");
        m_PerkIds.Insert("alchemy_potent");
        m_PerkIds.Insert("alchemy_steady");
        m_PerkIds.Insert("eng_efficient");
        m_PerkIds.Insert("eng_range");
    }

    override Widget Init()
    {
        layoutRoot = GetGame().GetWorkspace().CreateWidgets("MiningOresMod/GUI/layouts/SkillTree.layout");
        m_PointsText = TextWidget.Cast(layoutRoot.FindAnyWidget("PointsText"));
        m_SkillsText = TextWidget.Cast(layoutRoot.FindAnyWidget("SkillsText"));
        m_SkillsText2 = TextWidget.Cast(layoutRoot.FindAnyWidget("SkillsText2"));
        m_BtnClose = ButtonWidget.Cast(layoutRoot.FindAnyWidget("BtnClose"));

        m_PerkButtons.Clear();
        for (int i = 1; i <= PERK_COUNT; i++)
            m_PerkButtons.Insert(ButtonWidget.Cast(layoutRoot.FindAnyWidget("BtnPerk_" + i.ToString())));

        return layoutRoot;
    }

    override void OnShow()
    {
        super.OnShow();

        if (!m_IsInputActive)
        {
            GetGame().GetMission().AddActiveInputExcludes({"menu"});
            GetGame().GetInput().ChangeGameFocus(1);
            m_IsInputActive = true;
        }
        GetGame().GetUIManager().ShowUICursor(true);
        SetFocus(layoutRoot);

        // Show cached data immediately, then ask the server for fresh numbers
        Refresh();
        GetRPCManager().SendRPC(SkillManager.RPC_NAMESPACE, "RequestSkillTreeData", null, true);
    }

    override void OnHide()
    {
        super.OnHide();

        if (m_IsInputActive)
        {
            if (GetGame().GetMission())
                GetGame().GetMission().RemoveActiveInputExcludes({"menu"}, true);
            GetGame().GetInput().ResetGameFocus(-1);
            m_IsInputActive = false;
        }
        GetGame().GetUIManager().ShowUICursor(false);
    }

    override void Update(float timeslice)
    {
        super.Update(timeslice);

        // ESC closes the window
        if (GetUApi().GetInputByID(UAUIBack).LocalPress())
            Close();
    }

    // Called on open and whenever the server sends new data
    void Refresh()
    {
        SkillPlayerData data = SkillManager.GetClientData();
        if (!data || !layoutRoot)
            return;

        if (m_PointsText)
            m_PointsText.SetText("Total Level: " + data.GetTotalLevel().ToString() + "  |  Total XP: " + data.GetTotalXP().ToString() + "  |  Unspent Perk Points: " + data.SkillPoints.ToString());

        if (m_SkillsText && m_SkillsText2)
        {
            array<string> names = new array<string>;
            SkillPlayerData.GetSkillNames(names);

            string line1 = "";
            string line2 = "";
            foreach (int idx, string skillName : names)
            {
                string entry = skillName + " " + data.GetSkillLevel(skillName).ToString() + "     ";
                if (idx < 6)
                    line1 += entry;
                else
                    line2 += entry;
            }
            m_SkillsText.SetText(line1);
            m_SkillsText2.SetText(line2);
        }

        for (int i = 0; i < m_PerkButtons.Count(); i++)
            UpdateButton(m_PerkButtons[i], m_PerkIds[i], data);
    }

    protected void UpdateButton(ButtonWidget btn, string perkID, SkillPlayerData data)
    {
        if (!btn)
            return;

        if (data.UnlockedPerks && data.UnlockedPerks.Find(perkID) != -1)
        {
            btn.SetText("UNLOCKED");
            btn.Enable(false);
        }
        else if (data.SkillPoints > 0)
        {
            btn.SetText("UNLOCK (1 PT)");
            btn.Enable(true);
        }
        else
        {
            btn.SetText("NO POINTS");
            btn.Enable(false);
        }
    }

    override bool OnClick(Widget w, int x, int y, int button)
    {
        if (w == m_BtnClose)
        {
            Close();
            return true;
        }

        int idx = m_PerkButtons.Find(ButtonWidget.Cast(w));
        if (idx != -1)
        {
            GetRPCManager().SendRPC(SkillManager.RPC_NAMESPACE, "UnlockSkillPerkUI", new Param1<string>(m_PerkIds[idx]), true);
            return true;
        }

        return super.OnClick(w, x, y, button);
    }
};
