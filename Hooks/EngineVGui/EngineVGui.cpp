#include "EngineVGui.h"

#include "../../Features/ESP/ESP.h"
#include "../../Features/Vars.h"
#include "../../SDK/L4D2/Interfaces/IConVar.h"
using namespace Hooks;

static const unsigned short msg1_bytes[] = {
	0x0050, 0x006F, 0x006C, 0x006F, 0x006E, 0x0069, 0x0075, 0x006D, 0x0020,
	0x0078, 0x0020, 0x0041, 0x0073, 0x0074, 0x006F, 0x006C, 0x0066, 0x006F,
	0x0077, 0x0061, 0x0072, 0x0065, 0x0020, 0x004C, 0x0034, 0x0044, 0x0032,
	0x0020, 0x0042, 0x0061, 0x0073, 0x0065, 0x0020, 0x0057, 0x0069, 0x0074,
	0x0068, 0x0020, 0x0053, 0x006B, 0x0065, 0x0065, 0x0074, 0x0020, 0x004D,
	0x0065, 0x006E, 0x0075, 0x0020, 0x0062, 0x0079, 0x0020, 0x0066, 0x0072,
	0x0065, 0x006E, 0x0063, 0x0068, 0x0061, 0x0076, 0x0065, 0x006E, 0x0075,
	0x0065, 0x005F, 0x0020, 0x0061, 0x002E, 0x006B, 0x002E, 0x0061, 0x0020,
	0x0052, 0x0061, 0x006D, 0x0062, 0x0069, 0x007A, 0x007A, 0x0000
};
static const unsigned short msg2_bytes[] = {
	0x006D, 0x0079, 0x0020, 0x0064, 0x0069, 0x0073, 0x0063, 0x006F,
	0x0072, 0x0064, 0x0020, 0x003D, 0x0020, 0x0066, 0x0072, 0x0065,
	0x006E, 0x0063, 0x0068, 0x0061, 0x0076, 0x0065, 0x006E, 0x0075,
	0x0065, 0x005F, 0x0000
};

std::wstring Decode(const unsigned short* arr)
{
	std::wstring out;
	while (*arr) {
		out.push_back((wchar_t)*arr);
		arr++;
	}
	return out;
}
auto msg1 = Decode(msg1_bytes);
auto msg2 = Decode(msg2_bytes);
unsigned int __fastcall EngineVGui::GetPanel::Detour(void* ecx, void* edx, VGuiPanel_t type)
{
	return Table.Original<FN>(Index)(ecx, edx, type);
}

bool __fastcall EngineVGui::IsGameUIVisible::Detour(void* ecx, void* edx)
{
	return Table.Original<FN>(Index)(ecx, edx);
}

void __fastcall EngineVGui::ActivateGameUI::Detour(void* ecx, void* edx)
{
	Table.Original<FN>(Index)(ecx, edx);
}

void __fastcall EngineVGui::Paint::Detour(void* ecx, void* edx, int mode)
{
	Table.Original<FN>(Index)(ecx, edx, mode);

	if (!(mode & PAINT_UIPANELS))
		return;

	if (!G::Draw.m_nScreenW)
		G::Draw.m_nScreenW = I::BaseClient->GetScreenWidth();

	if (!G::Draw.m_nScreenH)
		G::Draw.m_nScreenH = I::BaseClient->GetScreenHeight();

	I::MatSystemSurface->StartDrawing();
	{
		if (Vars::Hitscan::AimFovCircle)
		{
			if (I::EngineClient->IsInGame())
			{
				//float flFOV = static_cast<float>(Vars::Visuals::FieldOfView.m_Var);
				static ConVar* fov = I::Cvars->FindVar("fov_desired");
				float FovDesired = fov->GetFloat();
				float flR = tanf(DEG2RAD(Vars::Hitscan::iFov) / 2.0f) / tanf(DEG2RAD(FovDesired) / 2.0f) * G::Draw.m_nScreenW;
				Color clr = Vars::Hitscan::AimFov;
				//clr.a() = static_cast<byte>(Vars::Visuals::AimFOVAlpha.m_Var);
				G::Draw.OutlinedCircle(G::Draw.m_nScreenW / 2, G::Draw.m_nScreenH / 2, flR, 68, clr);
			}
		}
		//Menu::Get().PaintTraverse();
		F::ESP.Render();

		G::Draw.String(EFonts::DEBUG, 5, 5, { 204,204,204,255 }, TXT_DEFAULT, msg1.c_str());	
		G::Draw.String(EFonts::DEBUG, 5, 20, { 204,204,204,255 }, TXT_DEFAULT, msg2.c_str());

	}
	I::MatSystemSurface->FinishDrawing();
}

void EngineVGui::Init()
{
	XASSERT(Table.Init(I::EngineVGui) == false);
	XASSERT(Table.Hook(&GetPanel::Detour, GetPanel::Index) == false);
	XASSERT(Table.Hook(&IsGameUIVisible::Detour, IsGameUIVisible::Index) == false);
	XASSERT(Table.Hook(&ActivateGameUI::Detour, ActivateGameUI::Index) == false);
	XASSERT(Table.Hook(&Paint::Detour, Paint::Index) == false);
}