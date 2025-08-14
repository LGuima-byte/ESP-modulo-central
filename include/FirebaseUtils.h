#ifndef FIREBASE_UTILS_H
#define FIREBASE_UTILS_H

#include <FirebaseESP32.h>
#include <Preferences.h>

class FirebaseUtils {
public:
  void begin();
  void saveUUID(String& UUID);

private:
  Preferences preferences;
  String savedUUID;
};

#endif