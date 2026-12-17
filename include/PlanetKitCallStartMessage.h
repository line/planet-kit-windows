// Copyright 2023 LINE Plus Corporation
//
// LINE Plus Corporation licenses this file to you under the Apache License,
// version 2.0 (the "License"); you may not use this file except in compliance
// with the License. You may obtain a copy of the License at:
//
//   https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
// WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the
// License for the specific language governing permissions and limitations
// under the License.

#pragma once

#include "PlanetKit.h"
#include "PlanetKitCommonTypes.h"

namespace PlanetKit {
    /**
     * Bytes of call start message string, which must not exceed 200 bytes including the null-termination character after being converted to UTF-8.
     */
    constexpr int CallStartMessageLength = 200;

    class PLANETKIT_API CallStartMessage;
    using CallStartMessagePtr = SharedPtr<CallStartMessage>;
    using CallStartMessageOptional = Optional<CallStartMessagePtr>;

    /**
     * Local representation of data exchanged between caller and callee before PlanetKitCall session is established
     */
    class PLANETKIT_API CallStartMessage {
    public :
        virtual ~CallStartMessage() { }

        /**
         * Creates the call start message.
         * @param strMessage Message data that you want to transfer to the peer, which must not exceed 200 bytes including the null-termination character after being converted to UTF-8.
         * @return CallStartMessagePtr
         * @remark
         *  - This API will return nullptr if szMessage is nullptr or if it exceeds 200 bytes after being converted to UTF-8. 
         */
        static CallStartMessagePtr Create(const WString& strMessage);

        /**
         * Gets the call start message.
         * @return String message that is encoded in UTF-16 and null-terminated.<br>It can be NullOptional.
         */
        virtual const WStringOptional& GetMessage() = 0;
    };
};