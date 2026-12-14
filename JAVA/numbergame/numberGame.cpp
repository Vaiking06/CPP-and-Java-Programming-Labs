#include <jni.h>
#include <cstdlib>
#include <ctime>
#include "NumberGuessingGame.h"

// Function to generate a random number between min and max
extern "C" JNIEXPORT jint JNICALL Java_NumberGuessingGame_generateRandomNumber(JNIEnv *env, jobject obj, jint min, jint max) {
    // Seed the random number generator
    std::srand(static_cast<unsigned int>(std::time(0)));
    return std::rand() % (max - min + 1) + min;  // Return a random number in the range [min, max]
}
