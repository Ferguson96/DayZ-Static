// Place at: P:\MiningOresMod\Scripts\5_Mission\SkillTreeMenu.c
// Visual UIScriptedMenu for the Skill Tree, synced via CF GetRPCManager()

class SkillTreeSnapshot
{
	int Level;
	int TotalXP;
	int SkillPoints;
	ref array&lt;string&gt; UnlockedPerks;

	void SkillTreeSnapshot()
	{
		Level = 1;
		TotalXP = 0;
		SkillPoints = 0;
		UnlockedPerks = new array<string>;
	}
}

class SkillTreeMenu : UIScriptedMenu
{
	protected TextWidget m_PointsText;
	protected ButtonWidget m_BtnClose;
	protected ButtonWidget m_BtnMining;
	protected ButtonWidget m_BtnSmithing;
	protected ButtonWidget m_BtnGunsmith;
	protected ButtonWidget m_BtnAlchemy;
	protected ButtonWidget m_BtnEngineering;

	protected ref SkillTreeSnapshot m_CurrentData;

	override Widget Init()
	{
		layoutRoot = GetGame().GetWorkspace().CreateWidgets("MiningOresMod/GUI/layouts/SkillTree.layout");
		m_PointsText = TextWidget.Cast(layoutRoot.FindAnyWidget("PointsText"));
		m_BtnClose = ButtonWidget.Cast(layoutRoot.FindAnyWidget("BtnClose"));
		m_BtnMining = ButtonWidget.Cast(layoutRoot.FindAnyWidget("BtnUnlock_Mining"));
		m_BtnSmithing = ButtonWidget.Cast(layoutRoot.FindAnyWidget("BtnUnlock_Smithing"));
		m_BtnGunsmith = ButtonWidget.Cast(layoutRoot.FindAnyWidget("BtnUnlock_Gunsmith"));
		m_BtnAlchemy = ButtonWidget.Cast(layoutRoot.FindAnyWidget("BtnUnlock_Alchemy"));
		m_BtnEngineering = ButtonWidget.Cast(layoutRoot.FindAnyWidget("BtnUnlock_Engineering"));

		return layoutRoot;
	}

	override void OnShow()
	{
		super.OnShow();
		GetGame().GetInput().ChangeGameFocus(1);
		SetFocus(layoutRoot);

		// Request latest snapshot from server via CF RPC
		GetRPCManager().SendRPC("MiningOresMod", "RequestSkillTreeData", null, true);
	}

	override void OnHide()
	{
		super.OnHide();
		GetGame().GetInput().ResetGameFocus();
	}

	void ApplySnapshot(SkillTreeSnapshot snap)
	{
		if (!snap)
			return;

		m_CurrentData = snap;

		if (m_PointsText)
		{
			m_PointsText.SetText("Level: " + snap.Level.ToString() + "  |  Total XP: " + snap.TotalXP.ToString() + "  |  Unspent Skill Points: " + snap.SkillPoints.ToString());
		}

		UpdateButton(m_BtnMining, "mining_speed", snap);
		UpdateButton(m_BtnSmithing, "smith_master", snap);
		UpdateButton(m_BtnGunsmith, "gunsmith_bulk", snap);
		UpdateButton(m_BtnAlchemy, "alchemy_potent", snap);
		UpdateButton(m_BtnEngineering, "eng_range", snap);
	}

	protected void UpdateButton(ButtonWidget btn, string perkID, SkillTreeSnapshot snap)
	{
		if (!btn || !snap)
			return;

		if (snap.UnlockedPerks && snap.UnlockedPerks.Find(perkID) != -1)
		{
			btn.SetText("UNLOCKED");
			btn.Enable(false);
		}
		else if (snap.SkillPoints > 0)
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
		if (w == m_BtnMining)
		{
			SendUnlock("mining_speed");
			return true;
		}
		if (w == m_BtnSmithing)
		{
			SendUnlock("smith_master");
			return true;
		}
		if (w == m_BtnGunsmith)
		{
			SendUnlock("gunsmith_bulk");
			return true;
		}
		if (w == m_BtnAlchemy)
		{
			SendUnlock("alchemy_potent");
			return true;
		}
		if (w == m_BtnEngineering)
		{
			SendUnlock("eng_range");
			return true;
		}

		return super.OnClick(w, x, y, button);
	}

	protected void SendUnlock(string perkID)
	{
		GetRPCManager().SendRPC("MiningOresMod", "UnlockSkillPerkUI", new Param1<string>(perkID), true);
	}
}
