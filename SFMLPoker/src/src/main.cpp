#include "Core/Game.h"

#include "../src/Animation/StartScene.h"
#include "../src/Animation/GUIAnimation.h"
int main()
{
    Game game(4); // AI个数，最多22个AI，一局最多23个人玩

	// 运行启动场景
	StartScene startScene(game.getgui()->getWindow(), game.getgui()->getFont());
	bool shouldContinue = startScene.run();

	// 检查是否继续到主游戏 
	if (!shouldContinue) {
		return 0; // 如果启动场景结束或窗口已关闭，则退出程序
	}
	//------------------------------------------------------------------

    game.StateRun();
    return 0;
}