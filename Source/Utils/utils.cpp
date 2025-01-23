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

	//// Calculate the distance between the cone and the player
	//float distance = AECalcDistCircleToCircle(&player.position, player.radius, &visionCone.position, visionCone.radius);

	//// Check if the player is within the radius
	//if (distance > 0) { // Player outside radius
	//	return false;
	//}

	//// Calculate the vector from the cone to the player
	//AEVec2 coneToPlayer = { player.position.x - visionCone.position.x,
	//						player.position.y - visionCone.position.y };

	//// Calculate the angle between the cone direction and the vector to the player 
	//float coneDirAngle = atan2f(coneToPlayer.y, coneToPlayer.x);
	//float rotationAngle = SetRotation(dir);
	//float startAngle = rotationAngle - (angleOfCone / 2.0f);
	//float endAngle = rotationAngle + (angleOfCone / 2.0f);

	//// Normalize the angles to be within the range of [0, 2*PI] 
	//startAngle = fmodf(startAngle + 2 * 3.1415926f, 2 * 3.1415926f);
	//endAngle = fmodf(endAngle + 2 * 3.1415926f, 2 * 3.1415926f);
	//coneDirAngle = fmodf(coneDirAngle + 2 * 3.1415926f, 2 * 3.1415926f);

	//// Check if the player's angle is within the cone's angle range 
	//if (startAngle < endAngle) {
	//	return (coneDirAngle >= startAngle && coneDirAngle <= endAngle);
	//}
	//else {
	//	return (coneDirAngle >= startAngle || coneDirAngle <= endAngle);
	//}
}