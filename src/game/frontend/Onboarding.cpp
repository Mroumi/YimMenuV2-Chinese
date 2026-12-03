#include "Onboarding.hpp"
#include "GUI.hpp"
#include "core/commands/Commands.hpp"
#include "core/commands/BoolCommand.hpp"
#include "game/backend/AnticheatBypass.hpp"
#include "game/pointers/Pointers.hpp"
#include <shellapi.h>

namespace YimMenu
{
	static BoolCommand _OnboardingComplete{"$onboardingcomplete", "", ""};

	void ProcessOnboarding()
	{
		if (_OnboardingComplete.GetState())
			return;

		static bool ensure_popup_open = [] {
			ImGui::OpenPopup("重要！请务必阅读！");
			GUI::SetOnboarding(true);
			return true;
		}();

		const auto window_size = ImVec2{700, 500};
		const auto window_position = ImVec2{(*Pointers.ScreenResX - window_size.x) / 2, (*Pointers.ScreenResY - window_size.y) / 2};

		ImGui::SetNextWindowSize(window_size, ImGuiCond_Once);
		ImGui::SetNextWindowPos(window_position, ImGuiCond_Once);

		if (ImGui::BeginPopupModal("重要！请务必阅读！", nullptr, ImGuiWindowFlags_NoSavedSettings))
		{
			ImGui::TextWrapped("%s",
			    "欢迎使用 YimMenuV2！你可以按 INSERT 或 Ctrl+\\ 打开菜单。随着 BattlEye 反作弊的引入，加入并留在公开战局的能力已受到严重限制。"
			    "你可以选择只和其他 YimMenu 用户一起游玩，也可以选择连接到受 BattlEye 保护的普通战局。"
			    "你会在三分钟内被自动踢出普通战局，并且可能会被暂时拉黑，"
			    "即使重新启用 BattlEye，也可能长达两天无法加入。");
			static int value = 0;
			ImGui::RadioButton("与 YimMenu 用户一起游玩", &value, 0);
			ImGui::SameLine();
			ImGui::RadioButton("与所有人一起游玩（已损坏！）", &value, 1);
			ImGui::TextWrapped("%s",
			    "你随时可以通过切换 网络 > 伪装 > 仅加入 YimMenu 战局 来更改你的选择。我们的官方仓库位于："
			    "https://github.com/YimMenu/YimMenuV2。请务必只从 GitHub 下载本菜单，以免感染恶意软件。"
			    "你可以使用该仓库报告错误、提出功能建议，并通过提交 Pull Request 来贡献代码。我们还拥有一个"
			    "Matrix 服务器（https://matrix.to/#/#yimmenu:matrix.org），用于与开发者更快速地沟通"
			    "以及其他用户。Matrix 是 Discord 的自由开源替代品，注册账户安全又简单。");
			if (ImGui::Button("打开 GitHub"))
			{
				ShellExecuteA(NULL, "open", "https://github.com/YimMenu/YimMenuV2", NULL, NULL, SW_SHOWNORMAL);
			}
			ImGui::SameLine();
			if (ImGui::Button("打开 Matrix 服务器"))
			{
				ShellExecuteA(NULL, "open", "https://matrix.to/#/#yimmenu:matrix.org", NULL, NULL, SW_SHOWNORMAL);
			}
			ImGui::TextWrapped("%s",
			    "请定期检查更新；我们每晚都会发布新版本。但最重要的是，尽情折腾，享受 YimMenu 的乐趣吧！");
			if (ImGui::Button("关闭"))
			{
				Commands::GetCommand<BoolCommand>("cheaterpool"_J)->SetState(!value);
				_OnboardingComplete.SetState(true);
				GUI::SetOnboarding(false);
				ImGui::CloseCurrentPopup();
			}
			ImGui::EndPopup();
		}
	}
}