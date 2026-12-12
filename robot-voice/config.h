#pragma once

#define PLUG_NAME "Robot Voice"
#define PLUG_MFR "Tuunanet"
#define PLUG_VERSION_HEX 0x00010000
#define PLUG_VERSION_STR "0.1.0"
#define PLUG_UNIQUE_ID 'RbtV'
#define PLUG_MFR_ID 'Tuun'
#define PLUG_URL_STR "https://github.com/tuunanet/audio-plugins"
#define PLUG_EMAIL_STR "47913151+tuunanet@users.noreply.github.com"
#define PLUG_COPYRIGHT_STR "Copyright 2026 Tuomo Tuunanen"
#define PLUG_CLASS_NAME RobotVoice

#define BUNDLE_NAME "RobotVoice"
#define BUNDLE_MFR "Tuunanet"
#define BUNDLE_DOMAIN "com"

#define SHARED_RESOURCES_SUBPATH "RobotVoice"

#define PLUG_CHANNEL_IO "1-1 2-2"

#define PLUG_LATENCY 0
#define PLUG_TYPE 0
#define PLUG_DOES_MIDI_IN 0
#define PLUG_DOES_MIDI_OUT 0
#define PLUG_DOES_MPE 0
#define PLUG_DOES_STATE_CHUNKS 1
#define PLUG_HAS_UI 1
#define PLUG_WIDTH 520
#define PLUG_HEIGHT 300
#define PLUG_FPS 60
#define PLUG_SHARED_RESOURCES 0
#define PLUG_HOST_RESIZE 0

#define AUV2_ENTRY RobotVoice_Entry
#define AUV2_ENTRY_STR "RobotVoice_Entry"
#define AUV2_FACTORY RobotVoice_Factory
#define AUV2_VIEW_CLASS RobotVoice_View
#define AUV2_VIEW_CLASS_STR "RobotVoice_View"

#define AAX_TYPE_IDS 'RV01', 'RV02'
#define AAX_TYPE_IDS_AUDIOSUITE 'RVA1', 'RVA2'
#define AAX_PLUG_MFR_STR "Tuunanet"
#define AAX_PLUG_NAME_STR "Robot Voice\nRbtV"
#define AAX_PLUG_CATEGORY_STR "Effect"
#define AAX_DOES_AUDIOSUITE 1

#define VST3_SUBCATEGORY "Fx"

#define CLAP_MANUAL_URL ""
#define CLAP_SUPPORT_URL "https://github.com/tuunanet/audio-plugins"
#define CLAP_DESCRIPTION "Ring modulation robot voice effect"
#define CLAP_FEATURES "audio-effect"

#define APP_NUM_CHANNELS 2
#define APP_N_VECTOR_WAIT 0
#define APP_MULT 1
#define APP_COPY_AUV3 0
#define APP_SIGNAL_VECTOR_SIZE 64

#define ROBOTO_FN "Roboto-Regular.ttf"
