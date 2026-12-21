/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef VIBRATOR_NAPI_ERROR_H
#define VIBRATOR_NAPI_ERROR_H

#include <map>
#include <string>

#include "napi/native_api.h"
#include "napi/native_node_api.h"

#include "sensors_errors.h"

namespace OHOS {
namespace Sensors {
namespace VibratorError {
constexpr char PARAMETER_PREFIX[] = "Parameter error. ";

inline std::string ParameterCount(int32_t expected, size_t actual)
{
    return "Incorrect parameter count. Expected: " + std::to_string(expected) + ", Actual: " + std::to_string(actual);
}

inline std::string ParamType(int32_t index, const std::string &expected, const std::string &actual)
{
    return "Param[" + std::to_string(index) + "] type mismatch. Expected: " + expected + ", Actual: " + actual;
}
} // namespace VibratorError

const std::map<int32_t, std::string> ERROR_MESSAGES = {
    {DEVICE_OPERATION_FAILED,  "Device operation failed."},
    {PERMISSION_DENIED,  "Permission verification failed."},
    {PARAMETER_ERROR,  "The parameter invalid."},
    {IS_NOT_SUPPORTED,  "Capability not supported because the device does not support the vibration function."},
};

napi_value CreateBusinessError(const napi_env &env, const int32_t errCode, const std::string &errMessage);
void ThrowErr(const napi_env &env, const int32_t errCode,  const std::string &printMsg);
std::optional<std::string> GetNapiError(int32_t errorCode);
const char *GetNapiTypeName(const napi_env &env, const napi_value &value);
} // namespace Sensors
} // namespace OHOS
#endif // VIBRATOR_NAPI_ERROR_H