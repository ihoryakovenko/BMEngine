#include "Engine/Engine.h"

#define SHARED_LIB_IMPLEMENTATION
#include <SharedLib.h>

#define SHARED_MATH_IMPLEMENTATION
#define MATH_ENABLE_ERROR_CHECK
#include <SharedMath.h>

int main()
{
	Engine::Main();	
}