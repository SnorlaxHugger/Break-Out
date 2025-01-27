#include "pch.h"

bool IsPlayerInVisionCone(Player player, Enemy visionCone, Direction dir, float angleOfCone) {

	float deltaX = player.position.x - visionCone.position.x;
	float deltaY = player.position.y - visionCone.position.y;
	float angle = abs(atan2f(deltaY, deltaX));

	// default check is right
	if (dir == LEFT)
	{
		deltaX = -deltaX;
		deltaY = -deltaY;
	}
	else if (dir == UP)
	{
		angle = abs(atan2f(deltaX, deltaY));
	}
	else if (dir == DOWN)
	{
		deltaX = -deltaX;
		deltaY = -deltaY;
		angle = abs(atan2f(deltaX, deltaY));
	}
	// this check is static, shd change to dynamic check in future

	// check radius (aka front check)
	float distance = AECalcDistCircleToCircle(&player.position, player.radius, &visionCone.position, visionCone.radius);


	if (distance < 0) { // Player inside radius
		// aka side check
		if (angle < (angleOfCone * 2))
		{
			return true;
		}
	}

	return false;
}