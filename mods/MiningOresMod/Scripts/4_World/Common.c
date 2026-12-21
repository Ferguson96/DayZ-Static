// P:\MiningOresMod\Scripts\4_World\Common.c
//
// Shared helpers used by every MiningOresMod system:
//  - MOM_Util:        inventory search / consume / spawn-near helpers (replaces the three
//                     identical MunitionsHelper / AlchemyHelper / EngineeringHelper classes)
//  - MOM_KitBase:     placeable kit that turns into a crafting station when placed
//  - MOM_StationBase: placed station that can't be picked up or put in cargo

class MOM_Util
{
    // Returns the first non-ruined item of className anywhere on the player (hands, clothing, bags)
    static ItemBase FindItem(PlayerBase player, string className)
    {
        if (!player)
            return null;

        array<EntityAI> items = new array<EntityAI>;
        player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, items);

        foreach (EntityAI ent : items)
        {
            if (!ent || !ent.IsKindOf(className))
                continue;

            ItemBase ib = ItemBase.Cast(ent);
            if (!ib || ib.IsRuined())
                continue;

            // Items without a quantity (e.g. a single tool) always count as "1"
            if (!ib.HasQuantity() || ib.GetQuantity() > 0)
                return ib;
        }
        return null;
    }

    static bool HasEnough(ItemBase item, float amount)
    {
        if (!item)
            return false;
        if (!item.HasQuantity())
            return amount <= 1;
        return item.GetQuantity() >= amount;
    }

    // Removes `amount` from a stack (deleting it when empty). amount < 0 = consume the whole item.
    static void Consume(ItemBase item, float amount = 1)
    {
        if (!item)
            return;

        if (amount < 0 || !item.HasQuantity())
        {
            item.Delete();
            return;
        }

        // destroy_forced = true: delete the item when it reaches its minimum quantity
        item.AddQuantity(-amount, false, true);
    }

    // Spawns an item on the ground next to `anchor` and returns it
    static ItemBase SpawnNear(Object anchor, string className, float spread = 0.4, float quantity = -1)
    {
        if (!anchor || className == "")
            return null;

        vector pos = anchor.GetPosition() + Vector(Math.RandomFloat(-spread, spread), 0, Math.RandomFloat(-spread, spread));
        pos[1] = GetGame().SurfaceY(pos[0], pos[2]);

        ItemBase item = ItemBase.Cast(GetGame().CreateObjectEx(className, pos, ECE_PLACE_ON_SURFACE));
        if (item && quantity > 0 && item.HasQuantity())
            item.SetQuantity(quantity);

        return item;
    }

    // Chat message to a real player (no-op for AI Survivors, which have no identity)
    static void Notify(PlayerBase player, string text)
    {
        if (player && player.GetIdentity())
            player.MessageAction(text);
    }
};

// ----------------------------------------------------------------------
// Placeable kit -> station
//
// NOTE: kits must NOT return IsBasebuildingKit() == true. For base-building kits the
// vanilla Hologram looks for a "<KitName>Placing" config class (e.g. "Forge_KitPlacing"),
// which this mod doesn't have, so placement silently fails. As plain deployables the
// hologram simply uses the kit's own model.
// ----------------------------------------------------------------------
class MOM_KitBase extends ItemBase
{
    // Override in each kit: the class name of the station it turns into
    string GetStationType()
    {
        return "";
    }

    // Override to configure the freshly placed station (e.g. set its owner)
    void OnStationPlaced(EntityAI station, PlayerBase player)
    {
    }

    override bool IsDeployable()
    {
        return true;
    }

    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionTogglePlaceObject);
        AddAction(ActionPlaceObject);
    }

    override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
    {
        super.OnPlacementComplete(player, position, orientation);

        // Also called on the client - only the server spawns the station
        if (!GetGame().IsServer() || GetStationType() == "")
            return;

        EntityAI station = EntityAI.Cast(GetGame().CreateObjectEx(GetStationType(), position, ECE_PLACE_ON_SURFACE));
        if (!station)
        {
            Print("[MiningOresMod] ERROR: failed to create station " + GetStationType());
            return;
        }

        station.SetPosition(position);
        station.SetOrientation(orientation);
        station.Update();

        OnStationPlaced(station, PlayerBase.Cast(player));

        // Deferred delete: the place action still references this kit until it finishes
        Delete();
    }
};

class MOM_StationBase extends ItemBase
{
    override bool CanPutInCargo(EntityAI parent)
    {
        return false;
    }

    override bool CanPutIntoHands(EntityAI parent)
    {
        return false;
    }
};
