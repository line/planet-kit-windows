// Copyright 2022 LINE Plus Corporation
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

#include "PlanetKitDataSessionDefine.h"
#include "PlanetKitSharedPtr.hpp"
#include "PlanetKitCommonTypes.h"

namespace PlanetKit {
    /**
     * Data session frame
     */
    class PLANETKIT_API DataSessionFrame {
    public:
        virtual ~DataSessionFrame() { }

        /**
         * Gets the data buffer.
         */
        virtual const ByteArray& GetBuffer() = 0;

        /**
         * Gets the time stamp.
         */
        virtual long long GetTimeStamp() = 0;

        /**
         * Gets the offset.
         */
        virtual long long GetOffset() = 0;

        /**
         * Gets the peer's ID.
         */
        virtual UserIdPtr GetUserID() = 0;
    };

    using DataSessionFramePtr = SharedPtr<DataSessionFrame>;
};