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

#include "PlanetKit.h"
#include "PlanetKitVideoCommon.h"
#include "PlanetKitAudioCommon.h"

#include "IPlanetKitConferenceEvent.h"

namespace PlanetKit {
    class PLANETKIT_API ConferenceParam;
    using ConferenceParamPtr = SharedPtr<ConferenceParam>;

    constexpr unsigned int MinCustomUserType = 1;
    constexpr unsigned int MaxCustomUserType = 9999;

    class PLANETKIT_API ConferenceParam {
    public:
        virtual ~ConferenceParam() { }

        /**
         * Creates an instance of the ConferenceParam class with an access token.
         * @param pMyID Local user's ID and service ID
         * @param strRoomID Room ID string, which should be encoded in UTF-16 and null-terminated
         * @param strRoomServiceID Room service ID string, which should be encoded in UTF-16 and null-terminated
         * @param strToken Access token string, which should be encoded in UTF-16 and null-terminated
         * @return
         *  - This API can fail if either strRoomID, strRoomServiceID, or strToken is nullptr.<br>
         *  - If failed to create a Configuration class, returns nullptr.
         */
        static ConferenceParamPtr CreateWithAccessToken(UserIdPtr pMyID, const WString& strRoomID, const WString& strRoomServiceID, const WString& strToken);

        /**
         * Gets the local user's display name string.
         * @return
         *  - String which is encoded in UTF-16 and null-terminated.
         */
        virtual const WStringOptional& GetDisplayName() = 0;

        /**
         * Gets the room ID string.
         * @return
         *  - String which is encoded in UTF-16 and null-terminated.
         */
        virtual const WString& GetRoomId() = 0;

        /**
         * Gets the room service ID string.
         * @return
         *  - String which is encoded in UTF-16 and null-terminated.
         */
        virtual const WString& GetRoomServiceId() = 0;

        /**
         * Gets the instance of the IConferenceEvent listener class.
         */
        virtual IConferenceEventPtr ConferenceEvent() = 0;
        
        /// Gets the "Allow Conference Without Mic" flag that you set.
        virtual bool IsAllowConferenceWithoutMic() = 0;

        /**
         * Gets the preferred video resolution and bitrate.
         * @param eResolution Preferred video resolution.
         * @param pBitrateKbps This will be set to 0 for default bitrate.
         */
        virtual bool PreferredVideoResolutionBitrate(EVideoResolution eResolution, int* pBitrateKbps) = 0;

        /**
         * Sets the display name.
         * @param strMyDisplayName The local user's display name string, which should be encoded in UTF-16 and null-terminated.<br>After being converted to UTF-8, it must not exceed 128 bytes including the null-termination character.
         * @remark
         *  - If the parameter is `NullOptional`, the `DisplayName` stored in the class will be cleared.<br>
         */
        virtual void SetDisplayName(const WStringOptional& strMyDisplayName) = 0;

        /**
         * Sets the room ID.
         * @param strRoomId Room ID string, which should be encoded in UTF-16 and null-terminated.
         * @remark
         *  - This API can fail when the parameter is nullptr.
         */
        virtual void SetRoomId(const WString& strRoomId) = 0;

        /**
         * Sets the room service ID.
         * @param strRoomServiceId Room service ID, which should be encoded in UTF-16 and null-terminated.
         * @remark
         *  - This API can fail when the parameter is nullptr.
         */
        virtual void SetRoomServiceId(const WString& strRoomServiceId) = 0;

        /**
         * Sets a conference callback event instance.
         * @param pEvent Event handler. The instance pointed to by pEvent must outlive the conference (it must remain alive until IConferenceEvent::OnDisconnected fires).
         * @remark
         *   Calling SetConferenceEvent is required before PlanetKitManager::JoinConference.
         *   IConferenceEvent::OnDisconnected determines the safe release point of the returned PlanetKitConferencePtr.
         *   The typical application pattern is to store pEvent as a data member of the same host class
         *   (for example, a UI page or controller) that also holds the PlanetKitConferencePtr returned
         *   by PlanetKitManager::JoinConference, so the handler's lifetime is naturally bound to the host.
         * @see PlanetKitManager::JoinConference
         * @see IConferenceEvent::OnDisconnected
         */
        virtual void SetConferenceEvent(IConferenceEventPtr pEvent) = 0;
        
        /**
         * Sets the "Allow Conference Without Mic" flag.<br>
         * Setting this flag to true enables joining the conference when PlanetKit can't start the microphone.
         */
        virtual void SetAllowConferenceWithoutMic(bool bAllowConferenceWithoutMic) = 0;

        /**
         * Sets the preferred video resolution bitrate.
         * @remark
         *   eResolution range [PLNK_VIDEO_RESOLUTION_THUMBNAIL : PLNK_VIDEO_RESOLUTION_MAX]<br>
         *   Do not set preferred bitrate to use the default PlanetKit bitrate.
         */
        virtual bool SetPreferredVideoResolutionBitrate(EVideoResolution eResolution, int nBitrateKbps) = 0;

        /// Gets the app server data.
        virtual const WString& GetAppServerData() = 0;

        /**
         * Sets the app server data.<br>
         * @param strAppServerData App server data that is encoded in UTF-16.
         * @remark
         *  - If the parameter is nullptr, the app server data stored in the class is cleared.<br>
         *  - After converting strAppServerData to UTF-8, if it exceeds 4096 bytes including the null-termination character, the connection will fail.<br>
         *  - In case of failure, the error code is PLNK_START_FAIL_REASON_TOO_LONG_APP_SERVER_DATA.
         */
        virtual void SetAppServerData(const WString& strAppServerData) = 0;

        /// Gets the access token.
        virtual const WString& GetAccessToken() = 0;

        /// Sets the media type.
        virtual void SetIsVideoCall(bool bVideoCall) = 0;

        /// Gets the local user's identifier information class.
        virtual UserIdPtr GetUser() const = 0;

        /// Checks whether the media type is a video call.
        virtual bool IsVideoCall() = 0;
                
        /// Gets the video sending capability.
        virtual const VideoCapabilityOptional SendVideoCapability() = 0;
        /// Gets the maximum link bandwidth in kbps for sending.
        virtual unsigned int GetMaxSendLinkBandwidth() = 0;
        /// Gets the maximum link bandwidth in kbps for receiving.
        virtual unsigned int GetMaxReceiveLinkBandwidth() = 0;

        // Set true to disable MLNS noise suppressor.
        /// Checks whether MLNS is used.
        virtual bool DisableMLNS() = 0;
        
        /// Checks AEC reference from user is used.
        virtual bool AecReferenceFromUser() = 0;

        /// Checks whether statistics are used.
        virtual bool EnableStatistics() = 0;

        /// Sets the video sending capability.
        virtual void SetSendVideoCapability(const SVideoCapability& sCapa) = 0;

        /// Sets the maximum link bandwidth in kbps for sending. Set 0 for default.
        virtual void SetMaxSendLinkBandwidth(unsigned int unMaxSendLinkBandwidth) = 0;
        /// Sets the maximum link bandwidth in kbps for receiving. Set 0 for default.
        virtual void SetMaxReceiveLinkBandwidth(unsigned int unMaxReceiveLinkBandwidth) = 0;

        /// Enables/Disables MLNS.
        virtual void SetDisableMLNS(bool bDisable) = 0; // Set true to disable MLNS noise suppressor.

        /// Sets the end tone path.
        virtual void SetEndTonePath(const WString& strEndTonePath) = 0;
        /// Has the default value as ./wav_files/end_16k.wav.
        virtual const WString& EndTonePath() = 0;

        /// Sets the AEC flag.
        virtual void SetAecReferenceFromUser(bool bAecReferenceFromUser) = 0;

        /// Sets the flag for using statistics.
        virtual void SetEnableStatistics(bool bEnableStatistics) = 0;

        /// Sets the audio description update callback interval (ms).
        /// If you do not want the callback, set bUse to false.
        virtual void SetAudioDescriptionInfo(bool bUse, unsigned int unAudioDescriptionInterval) = 0;

        /// Gets the audio description information.
        virtual const AudioDescriptionInfo& GetAudioDescriptionInfo() = 0;

        /**
         * Sets whether the end tone should be played regardless of the conference state.
         * @remark
         *  - When set to `true`, this function allows the end tone to be played regardless of the conference state.<br>
         *  - The default value is `false`.
         */
        virtual void PlayEndtoneRegardlessOfConferenceState(bool bPlayEndtone) = 0;

        /**
         * Gets whether the end tone should be played regardless of the conference state.
         */
        virtual bool IsPlayEndtoneRegardlessOfConferenceState() = 0;

        /**
         * Retrieves the initial state of the local user's video. If it is set to PLNK_INITIAL_MY_VIDEO_STATE_PAUSE, the local video is paused when the conference starts.
         */
        virtual EInitialMyVideoState GetInitialMyVideoState() = 0;

        /**
         * Sets the initial state of the local user's video. If it is set to PLNK_INITIAL_MY_VIDEO_STATE_PAUSE, the local video is paused when the conference starts.
         */
        virtual void SetInitialMyVideoState(EInitialMyVideoState eInitialMyVideoState) = 0;

        /**
         * Sets the custom user type.<br>
         * This is an optional parameter that can be used to define a custom user type for the local user.<br>
         * The custom user type is represented as an unsigned integer value.
         *
         * @param customUserType The custom user type value, which should be in the range of 1 to 9999.
         *
         * @remark If the value of customUserType falls outside the range of `MinCustomUserType` to `MaxCustomUserType`, the assignment fails and the previously set value is retained.
         *
         * @see MinCustomUserType
         * @see MaxCustomUserType
         */
        virtual bool SetCustomUserType(unsigned int customUserType) = 0;

        /**
         * Gets the custom user type.
         *
         * @see SetCustomUserType
         */
        virtual unsigned int GetCustomUserType() = 0;

        /**
         * Retrieves the initial state of the local user's audio. If it is set to PLNK_INITIAL_MY_AUDIO_STATE_MUTED,
         * the local audio is muted and the microphone is not used when the conference starts.
         */
        virtual EInitialMyAudioState GetInitialMyAudioState() = 0;

        /**
         * Sets the initial state of the local user's audio. If it is set to PLNK_INITIAL_MY_AUDIO_STATE_MUTED,
         * the local audio is muted and the microphone is not used when the conference starts.
         */
        virtual void SetInitialMyAudioState(EInitialMyAudioState eInitialMyAudioState) = 0;
    };
}
