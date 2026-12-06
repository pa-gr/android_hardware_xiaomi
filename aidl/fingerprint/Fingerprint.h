/*
 * Copyright (C) 2024 The LineageOS Project
 *               2024 Paranoid Android
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <aidl/android/hardware/biometrics/fingerprint/BnFingerprint.h>
#include <vendor/xiaomi/hardware/fingerprintextension/1.0/IXiaomiFingerprint.h>

#include "FingerprintConfig.h"
#include "LockoutTracker.h"
#include "Session.h"
#include "UdfpsHandler.h"

using ::aidl::android::hardware::biometrics::fingerprint::FingerprintSensorType;
using ::aidl::android::hardware::biometrics::fingerprint::ISession;
using ::aidl::android::hardware::biometrics::fingerprint::ISessionCallback;
using ::aidl::android::hardware::biometrics::fingerprint::SensorProps;
using ::vendor::xiaomi::hardware::fingerprintextension::V1_0::IXiaomiFingerprint;

namespace aidl::android::hardware::biometrics::fingerprint {

class XiaomiFingerprint : public IXiaomiFingerprint {
  public:
    XiaomiFingerprint(fingerprint_device_t* device) : mDevice(device) {}

    ::android::hardware::Return<int32_t> extCmd(int32_t cmd, int32_t param) override;

  private:
    fingerprint_device_t* mDevice;
};

class Fingerprint : public BnFingerprint {
  public:
    Fingerprint(std::shared_ptr<FingerprintConfig> config);
    ~Fingerprint();

    ndk::ScopedAStatus getSensorProps(std::vector<SensorProps>* _aidl_return) override;
    ndk::ScopedAStatus createSession(int32_t sensorId, int32_t userId,
                                     const std::shared_ptr<ISessionCallback>& cb,
                                     std::shared_ptr<ISession>* out) override;

  private:
    fingerprint_device_t* openFingerprintHal(const char* class_name, const char* module_id);
    std::vector<SensorLocation> getSensorLocations();
    static void notify(const fingerprint_msg_t* msg);

    std::shared_ptr<FingerprintConfig> mConfig;
    std::shared_ptr<Session> mSession;
    LockoutTracker mLockoutTracker;
    FingerprintSensorType mSensorType;

    fingerprint_device_t* mDevice;
    UdfpsHandlerFactory* mUdfpsHandlerFactory;
    UdfpsHandler* mUdfpsHandler;
    ::android::sp<XiaomiFingerprint> mXiaomiFingerprint;
};

}  // namespace aidl::android::hardware::biometrics::fingerprint
