#include "FirebaseUtils.h"

void FirebaseUtils::begin() {
  preferences.begin("uuid", false);
}

void saveUUID(String& UUID) {

}