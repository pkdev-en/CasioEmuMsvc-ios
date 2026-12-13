//
// Created by 15874 on 2024/8/9.
//
#include "vibration.h"
bool setting_DisableVibration = false;
#ifdef __ANDROID__
#include <SDL.h>
#include <jni.h>

void Vibration::vibrate(long milliseconds) {
	if (setting_DisableVibration)
		return;
	JNIEnv* env = (JNIEnv*)SDL_AndroidGetJNIEnv();
	if (!env)
		return;
	jclass activityClass = env->FindClass("com/tele/u8emulator/Game");
	if (!activityClass)
		return;
	jmethodID vibrateMethod = env->GetStaticMethodID(activityClass, "nativeVibrate", "(J)V");
	if (vibrateMethod)
		env->CallStaticVoidMethod(activityClass, vibrateMethod, (jlong)milliseconds);
	// The SDL thread never returns to Java, so local refs must be freed here.
	env->DeleteLocalRef(activityClass);
}
#elif defined(__IOS__)
#include "IOSNativeBridge.h"

void Vibration::vibrate(long milliseconds)
{
    if (setting_DisableVibration)
        return;

    nativeVibrate(milliseconds);
}
#else
void Vibration::vibrate(long milliseconds) {
}
#endif