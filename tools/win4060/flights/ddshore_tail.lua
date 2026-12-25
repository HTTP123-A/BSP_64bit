
-- ==== [ddshore] flight (test package only, behind newmis_tail.lua): the cruisers hold fire, only the destroyers can silence the guns ====
DDS_hold = { "Toledo","Rochester","Jamaica","Kenya" }
DDS_inner = NMATick
NMATick = function() DDS_inner(); for _, n in ipairs(DDS_hold) do local u = FindEntity(n); if u and not u.Dead then pcall(UnitHoldFire, u) end end end
