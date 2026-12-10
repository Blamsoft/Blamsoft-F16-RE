// F-16 Analog Filter Main
// Copyright 2013 Blamsoft, Inc.
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

enum tagIndex {
    // custom_properties
    instance,
    seconds,
    mode,
    display_mode,
    frequency,
    envelope_amount,
    note_amount,
    resonance,
    compensation,
    drive,
    output,
    mix,
    quality,
    audio_in_frequency_trim,
    audio_in_resonance_trim,
    sizeofTags,
};

static void CreateTagTable(int *tags) {
    // Custom Properties
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    // Instance
    TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "instance");
    TJBox_Tag propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[instance] = (int)propertyTag;
    // Seconds
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "seconds");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[seconds] = (int)propertyTag;
    // Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mode] = (int)propertyTag;
    // Display Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "display_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[display_mode] = (int)propertyTag;
    // Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "frequency");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[frequency] = (int)propertyTag;
    // Envelope Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "envelope_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[envelope_amount] = (int)propertyTag;
    // Note Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_amount] = (int)propertyTag;
    // Resonance
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "resonance");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[resonance] = (int)propertyTag;
    // Compensation
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "compensation");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[compensation] = (int)propertyTag;
    // Drive
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "drive");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[drive] = (int)propertyTag;
    // Output
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "output");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[output] = (int)propertyTag;
    // Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mix] = (int)propertyTag;
    // Quality
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "quality");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[quality] = (int)propertyTag;
    // Frequency Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_frequency_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_frequency_trim] = (int)propertyTag;
    // Resonance Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_resonance_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_resonance_trim] = (int)propertyTag;
}

typedef struct buffers {
    // buffers
    TJBox_AudioSample *audio_in_left_1_samples;
    TJBox_AudioSample *audio_in_left_1_samples_prev;
    TJBox_AudioSample *audio_in_right_1_samples;
    TJBox_AudioSample *audio_in_right_1_samples_prev;
    TJBox_AudioSample *audio_in_left_2_samples;
    TJBox_AudioSample *audio_in_left_2_samples_prev;
    TJBox_AudioSample *audio_in_right_2_samples;
    TJBox_AudioSample *audio_in_right_2_samples_prev;
    TJBox_AudioSample *audio_in_left_3_samples;
    TJBox_AudioSample *audio_in_left_3_samples_prev;
    TJBox_AudioSample *audio_in_right_3_samples;
    TJBox_AudioSample *audio_in_right_3_samples_prev;
    TJBox_AudioSample *audio_in_left_4_samples;
    TJBox_AudioSample *audio_in_left_4_samples_prev;
    TJBox_AudioSample *audio_in_right_4_samples;
    TJBox_AudioSample *audio_in_right_4_samples_prev;
    TJBox_AudioSample *audio_in_left_5_samples;
    TJBox_AudioSample *audio_in_left_5_samples_prev;
    TJBox_AudioSample *audio_in_right_5_samples;
    TJBox_AudioSample *audio_in_right_5_samples_prev;
    TJBox_AudioSample *audio_in_left_6_samples;
    TJBox_AudioSample *audio_in_left_6_samples_prev;
    TJBox_AudioSample *audio_in_right_6_samples;
    TJBox_AudioSample *audio_in_right_6_samples_prev;
    TJBox_AudioSample *audio_in_left_7_samples;
    TJBox_AudioSample *audio_in_left_7_samples_prev;
    TJBox_AudioSample *audio_in_right_7_samples;
    TJBox_AudioSample *audio_in_right_7_samples_prev;
    TJBox_AudioSample *audio_in_left_8_samples;
    TJBox_AudioSample *audio_in_left_8_samples_prev;
    TJBox_AudioSample *audio_in_right_8_samples;
    TJBox_AudioSample *audio_in_right_8_samples_prev;
    TJBox_AudioSample *audio_in_frequency_samples;
    TJBox_AudioSample *audio_in_frequency_samples_prev;
    TJBox_AudioSample *audio_in_resonance_samples;
    TJBox_AudioSample *audio_in_resonance_samples_prev;
    TJBox_AudioSample *audio_out_left_1_samples;
    TJBox_AudioSample *audio_out_left_1_samples_prev;
    TJBox_AudioSample *audio_out_right_1_samples;
    TJBox_AudioSample *audio_out_right_1_samples_prev;
    TJBox_AudioSample *audio_out_left_2_samples;
    TJBox_AudioSample *audio_out_left_2_samples_prev;
    TJBox_AudioSample *audio_out_right_2_samples;
    TJBox_AudioSample *audio_out_right_2_samples_prev;
    TJBox_AudioSample *audio_out_left_3_samples;
    TJBox_AudioSample *audio_out_left_3_samples_prev;
    TJBox_AudioSample *audio_out_right_3_samples;
    TJBox_AudioSample *audio_out_right_3_samples_prev;
    TJBox_AudioSample *audio_out_left_4_samples;
    TJBox_AudioSample *audio_out_left_4_samples_prev;
    TJBox_AudioSample *audio_out_right_4_samples;
    TJBox_AudioSample *audio_out_right_4_samples_prev;
    TJBox_AudioSample *audio_out_left_5_samples;
    TJBox_AudioSample *audio_out_left_5_samples_prev;
    TJBox_AudioSample *audio_out_right_5_samples;
    TJBox_AudioSample *audio_out_right_5_samples_prev;
    TJBox_AudioSample *audio_out_left_6_samples;
    TJBox_AudioSample *audio_out_left_6_samples_prev;
    TJBox_AudioSample *audio_out_right_6_samples;
    TJBox_AudioSample *audio_out_right_6_samples_prev;
    TJBox_AudioSample *audio_out_left_7_samples;
    TJBox_AudioSample *audio_out_left_7_samples_prev;
    TJBox_AudioSample *audio_out_right_7_samples;
    TJBox_AudioSample *audio_out_right_7_samples_prev;
    TJBox_AudioSample *audio_out_left_8_samples;
    TJBox_AudioSample *audio_out_left_8_samples_prev;
    TJBox_AudioSample *audio_out_right_8_samples;
    TJBox_AudioSample *audio_out_right_8_samples_prev;
    TJBox_Value audio_in_left_1_buffer;
    TJBox_Value audio_in_right_1_buffer;
    TJBox_Value audio_in_left_2_buffer;
    TJBox_Value audio_in_right_2_buffer;
    TJBox_Value audio_in_left_3_buffer;
    TJBox_Value audio_in_right_3_buffer;
    TJBox_Value audio_in_left_4_buffer;
    TJBox_Value audio_in_right_4_buffer;
    TJBox_Value audio_in_left_5_buffer;
    TJBox_Value audio_in_right_5_buffer;
    TJBox_Value audio_in_left_6_buffer;
    TJBox_Value audio_in_right_6_buffer;
    TJBox_Value audio_in_left_7_buffer;
    TJBox_Value audio_in_right_7_buffer;
    TJBox_Value audio_in_left_8_buffer;
    TJBox_Value audio_in_right_8_buffer;
    TJBox_Value audio_in_frequency_buffer;
    TJBox_Value audio_in_resonance_buffer;
    TJBox_Value audio_out_left_1_buffer;
    TJBox_Value audio_out_right_1_buffer;
    TJBox_Value audio_out_left_2_buffer;
    TJBox_Value audio_out_right_2_buffer;
    TJBox_Value audio_out_left_3_buffer;
    TJBox_Value audio_out_right_3_buffer;
    TJBox_Value audio_out_left_4_buffer;
    TJBox_Value audio_out_right_4_buffer;
    TJBox_Value audio_out_left_5_buffer;
    TJBox_Value audio_out_right_5_buffer;
    TJBox_Value audio_out_left_6_buffer;
    TJBox_Value audio_out_right_6_buffer;
    TJBox_Value audio_out_left_7_buffer;
    TJBox_Value audio_out_right_7_buffer;
    TJBox_Value audio_out_left_8_buffer;
    TJBox_Value audio_out_right_8_buffer;
    int audio_in_left_1_sample_count;
    int audio_in_right_1_sample_count;
    int audio_in_left_2_sample_count;
    int audio_in_right_2_sample_count;
    int audio_in_left_3_sample_count;
    int audio_in_right_3_sample_count;
    int audio_in_left_4_sample_count;
    int audio_in_right_4_sample_count;
    int audio_in_left_5_sample_count;
    int audio_in_right_5_sample_count;
    int audio_in_left_6_sample_count;
    int audio_in_right_6_sample_count;
    int audio_in_left_7_sample_count;
    int audio_in_right_7_sample_count;
    int audio_in_left_8_sample_count;
    int audio_in_right_8_sample_count;
    int audio_in_frequency_sample_count;
    int audio_in_resonance_sample_count;
    int audio_out_left_1_sample_count;
    int audio_out_right_1_sample_count;
    int audio_out_left_2_sample_count;
    int audio_out_right_2_sample_count;
    int audio_out_left_3_sample_count;
    int audio_out_right_3_sample_count;
    int audio_out_left_4_sample_count;
    int audio_out_right_4_sample_count;
    int audio_out_left_5_sample_count;
    int audio_out_right_5_sample_count;
    int audio_out_left_6_sample_count;
    int audio_out_right_6_sample_count;
    int audio_out_left_7_sample_count;
    int audio_out_right_7_sample_count;
    int audio_out_left_8_sample_count;
    int audio_out_right_8_sample_count;
} buffers_t;

typedef struct instance {
    int tags[sizeofTags];
    data_t *data_cur;
    data_t *data_prev;
    outputs_t *outputs_cur;
    outputs_t *outputs_prev;
    buffers_t *buffers;
    dsp_t *dsp_cur;
    dsp_t *dsp_prev;
    bool crossfade;
    double crossfade_counter;
    double crossfade_increment;
} instance_t;

void *JBox_Export_CreateNativeObject(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iParams) {} // unused
    SetupDebug();
    WriteDebug("CreateNativeObject: %s\n", iOperation);
    instance_t *myInstance = NULL;
    if (*iOperation == 'I' && iParamCount == 0) {
        // instance
        myInstance = new instance_t;
        CreateTagTable(myInstance->tags);
        myInstance->data_cur = new data_t();
        myInstance->data_prev = new data_t();
        myInstance->outputs_cur = new outputs_t();
        myInstance->outputs_prev = new outputs_t();
        myInstance->buffers = new buffers_t;
        #if BLAM_MALLOC
        int alignment = JBox_GetMemoryAlignment();
        #endif
        myInstance->buffers->audio_in_left_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_1_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_1_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_1_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_1_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_2_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_2_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_2_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_2_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_3_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_3_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_3_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_3_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_3_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_3_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_3_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_3_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_4_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_4_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_4_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_4_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_4_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_4_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_4_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_4_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_5_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_5_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_5_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_5_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_5_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_5_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_5_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_5_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_6_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_6_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_6_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_6_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_6_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_6_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_6_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_6_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_7_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_7_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_7_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_7_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_7_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_7_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_7_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_7_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_8_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_8_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_left_8_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_left_8_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_8_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_8_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_right_8_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_right_8_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_frequency_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_frequency_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_frequency_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_frequency_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_resonance_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_resonance_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_resonance_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_resonance_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_1_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_1_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_1_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_1_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_2_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_2_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_2_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_2_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_3_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_3_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_3_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_3_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_3_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_3_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_3_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_3_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_4_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_4_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_4_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_4_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_4_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_4_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_4_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_4_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_5_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_5_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_5_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_5_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_5_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_5_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_5_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_5_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_6_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_6_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_6_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_6_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_6_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_6_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_6_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_6_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_7_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_7_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_7_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_7_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_7_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_7_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_7_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_7_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_8_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_8_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_left_8_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_left_8_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_8_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_8_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_right_8_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_right_8_samples_prev, 0, BATCH_SIZE);
        myInstance->dsp_cur = new dsp_t(myInstance->data_cur, myInstance->outputs_cur);
        myInstance->dsp_prev = new dsp_t(myInstance->data_prev, myInstance->outputs_cur);
        myInstance->crossfade = false;
        WriteDebug("Created instance! myInstance @ %x\n", myInstance);
    }
    else {
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
    }
    return myInstance;
}

void JBox_Export_RenderRealtime(void *iInstanceData, const TJBox_PropertyDiff iPropertyDiffs[], TJBox_UInt32 iDiffCount) {
    // receive the instance struct
    instance_t *myInstance = (instance_t*)iInstanceData;
    if (!myInstance) {
        WriteDebug("myInstance @ NULL\n");
        return;
    }
    data_t *curData = myInstance->data_cur;
    data_t *prevData = myInstance->data_prev;
    outputs_t *curOutputs = myInstance->outputs_cur;
    outputs_t *prevOutputs = myInstance->outputs_prev;
    buffers_t *myBuffers = myInstance->buffers;
    dsp_t *curDSP = myInstance->dsp_cur;
    dsp_t *prevDSP = myInstance->dsp_prev;
    // process incoming property changes
    if (iDiffCount > 0) {
        for (int i = 0; i < (int)iDiffCount; i++) {
            // update note states
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/note_states")) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                int velocity = (int)JBox_GetNumber(value);
                curDSP->note(iPropertyDiffs[i].fAtFrameIndex, (int)iPropertyDiffs[i].fPropertyTag, velocity);
                WriteDebug("Note %d, Velocity %d\n", (int)iPropertyDiffs[i].fPropertyTag, velocity);
                continue;
            }
            // update curData
            if (myInstance->tags[instance] == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance! myInstance @ %x\n", myInstance);
            }
            else if (kJBox_EnvironmentMasterTune == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value master_tune = iPropertyDiffs[i].fCurrentValue;
                curData->master_tune = (int)JBox_GetNumber(master_tune);
                curData->master_tune_value = 440*(double)pow(2, curData->master_tune/1200.0);
                WriteDebug("Master Tune Value: %f\n", curData->master_tune_value);
            }
            else if (kJBox_EnvironmentSystemSampleRate == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value system_sample_rate = iPropertyDiffs[i].fCurrentValue;
                curData->system_sample_rate = (int)JBox_GetNumber(system_sample_rate);
                WriteDebug("System Sample Rate: %d\n", curData->system_sample_rate);
            }
            else if (kJBox_EnvironmentInstanceID == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance ID!\n");
            }
            else if (kJBox_TransportPlayPos == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                double play_pos = (double)JBox_GetNumber(value);
                curDSP->transport(play_pos);
            }
            else if (kJBox_TransportTempo == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value tempo = iPropertyDiffs[i].fCurrentValue;
                curData->tempo = (double)JBox_GetNumber(tempo);
                WriteDebug("Tempo: %f\n", curData->tempo);
            }
            else if (kJBox_TransportRequestResetAudio == (int)iPropertyDiffs[i].fPropertyTag) {
                curDSP->reset();
            }
            else if (myInstance->tags[seconds] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[mode] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value mode = iPropertyDiffs[i].fCurrentValue;
                curData->mode = (int)JBox_GetNumber(mode);
                WriteDebug("Mode: %s\n", mode_names[curData->mode]);
            }
            else if (myInstance->tags[display_mode] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value display_mode = iPropertyDiffs[i].fCurrentValue;
                curData->display_mode = (int)JBox_GetNumber(display_mode);
                WriteDebug("Display Mode: %s\n", display_mode_names[curData->display_mode]);
            }
            else if (myInstance->tags[frequency] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value frequency = iPropertyDiffs[i].fCurrentValue;
                curData->frequency = (double)JBox_GetNumber(frequency);
                WriteDebug("Frequency: %f\n", curData->frequency);
            }
            else if (myInstance->tags[envelope_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value envelope_amount = iPropertyDiffs[i].fCurrentValue;
                curData->envelope_amount = (double)JBox_GetNumber(envelope_amount);
                WriteDebug("Envelope Amount: %f\n", curData->envelope_amount);
            }
            else if (myInstance->tags[note_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value note_amount = iPropertyDiffs[i].fCurrentValue;
                curData->note_amount = (double)JBox_GetNumber(note_amount);
                WriteDebug("Note Amount: %f\n", curData->note_amount);
            }
            else if (myInstance->tags[resonance] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value resonance = iPropertyDiffs[i].fCurrentValue;
                curData->resonance = (double)JBox_GetNumber(resonance);
                WriteDebug("Resonance: %f\n", curData->resonance);
            }
            else if (myInstance->tags[compensation] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value compensation = iPropertyDiffs[i].fCurrentValue;
                curData->compensation = (double)JBox_GetNumber(compensation);
                WriteDebug("Compensation: %f\n", curData->compensation);
            }
            else if (myInstance->tags[drive] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value drive = iPropertyDiffs[i].fCurrentValue;
                curData->drive = (double)JBox_GetNumber(drive);
                WriteDebug("Drive: %f\n", curData->drive);
            }
            else if (myInstance->tags[output] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value output = iPropertyDiffs[i].fCurrentValue;
                curData->output = (double)JBox_GetNumber(output);
                WriteDebug("Output: %f\n", curData->output);
            }
            else if (myInstance->tags[mix] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value mix = iPropertyDiffs[i].fCurrentValue;
                curData->mix = (double)JBox_GetNumber(mix);
                WriteDebug("Mix: %f\n", curData->mix);
            }
            else if (myInstance->tags[quality] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)20;
                }
                TJBox_Value quality = iPropertyDiffs[i].fCurrentValue;
                curData->quality = (int)JBox_GetNumber(quality);
                WriteDebug("Quality: %s\n", quality_names[curData->quality]);
            }
            else if (myInstance->tags[audio_in_frequency_trim] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_in_frequency_trim = iPropertyDiffs[i].fCurrentValue;
                curData->audio_in_frequency_trim = (double)JBox_GetNumber(audio_in_frequency_trim);
                WriteDebug("Frequency Trim: %f\n", curData->audio_in_frequency_trim);
            }
            else if (myInstance->tags[audio_in_resonance_trim] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_in_resonance_trim = iPropertyDiffs[i].fCurrentValue;
                curData->audio_in_resonance_trim = (double)JBox_GetNumber(audio_in_resonance_trim);
                WriteDebug("Resonance Trim: %f\n", curData->audio_in_resonance_trim);
            }
            else if (kJBox_AudioInputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Left 1 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_left_1_buffer = value;
                    myBuffers->audio_in_left_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Right 1 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_right_1_buffer = value;
                    myBuffers->audio_in_right_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Left 2 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_left_2_buffer = value;
                    myBuffers->audio_in_left_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Right 2 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_right_2_buffer = value;
                    myBuffers->audio_in_right_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Left 3 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_left_3_buffer = value;
                    myBuffers->audio_in_left_3_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Right 3 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_right_3_buffer = value;
                    myBuffers->audio_in_right_3_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Left 4 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_left_4_buffer = value;
                    myBuffers->audio_in_left_4_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Right 4 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_right_4_buffer = value;
                    myBuffers->audio_in_right_4_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Left 5 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_left_5_buffer = value;
                    myBuffers->audio_in_left_5_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Right 5 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_right_5_buffer = value;
                    myBuffers->audio_in_right_5_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Left 6 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_left_6_buffer = value;
                    myBuffers->audio_in_left_6_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Right 6 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_right_6_buffer = value;
                    myBuffers->audio_in_right_6_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Left 7 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_left_7_buffer = value;
                    myBuffers->audio_in_left_7_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Right 7 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_right_7_buffer = value;
                    myBuffers->audio_in_right_7_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Left 8 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_left_8_buffer = value;
                    myBuffers->audio_in_left_8_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Right 8 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_right_8_buffer = value;
                    myBuffers->audio_in_right_8_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Frequency Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_frequency_buffer = value;
                    myBuffers->audio_in_frequency_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_resonance");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input Resonance Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_resonance_buffer = value;
                    myBuffers->audio_in_resonance_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_left_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_left_1_connected = JBox_GetBoolean(audio_in_left_1_connected) != 0;
                    WriteDebug("Audio Input Left 1 Connected: %s\n", bool_names[curData->audio_in_left_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_right_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_right_1_connected = JBox_GetBoolean(audio_in_right_1_connected) != 0;
                    WriteDebug("Audio Input Right 1 Connected: %s\n", bool_names[curData->audio_in_right_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_left_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_left_2_connected = JBox_GetBoolean(audio_in_left_2_connected) != 0;
                    WriteDebug("Audio Input Left 2 Connected: %s\n", bool_names[curData->audio_in_left_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_right_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_right_2_connected = JBox_GetBoolean(audio_in_right_2_connected) != 0;
                    WriteDebug("Audio Input Right 2 Connected: %s\n", bool_names[curData->audio_in_right_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_left_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_left_3_connected = JBox_GetBoolean(audio_in_left_3_connected) != 0;
                    WriteDebug("Audio Input Left 3 Connected: %s\n", bool_names[curData->audio_in_left_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_right_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_right_3_connected = JBox_GetBoolean(audio_in_right_3_connected) != 0;
                    WriteDebug("Audio Input Right 3 Connected: %s\n", bool_names[curData->audio_in_right_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_left_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_left_4_connected = JBox_GetBoolean(audio_in_left_4_connected) != 0;
                    WriteDebug("Audio Input Left 4 Connected: %s\n", bool_names[curData->audio_in_left_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_right_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_right_4_connected = JBox_GetBoolean(audio_in_right_4_connected) != 0;
                    WriteDebug("Audio Input Right 4 Connected: %s\n", bool_names[curData->audio_in_right_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_left_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_left_5_connected = JBox_GetBoolean(audio_in_left_5_connected) != 0;
                    WriteDebug("Audio Input Left 5 Connected: %s\n", bool_names[curData->audio_in_left_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_right_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_right_5_connected = JBox_GetBoolean(audio_in_right_5_connected) != 0;
                    WriteDebug("Audio Input Right 5 Connected: %s\n", bool_names[curData->audio_in_right_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_left_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_left_6_connected = JBox_GetBoolean(audio_in_left_6_connected) != 0;
                    WriteDebug("Audio Input Left 6 Connected: %s\n", bool_names[curData->audio_in_left_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_right_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_right_6_connected = JBox_GetBoolean(audio_in_right_6_connected) != 0;
                    WriteDebug("Audio Input Right 6 Connected: %s\n", bool_names[curData->audio_in_right_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_left_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_left_7_connected = JBox_GetBoolean(audio_in_left_7_connected) != 0;
                    WriteDebug("Audio Input Left 7 Connected: %s\n", bool_names[curData->audio_in_left_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_right_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_right_7_connected = JBox_GetBoolean(audio_in_right_7_connected) != 0;
                    WriteDebug("Audio Input Right 7 Connected: %s\n", bool_names[curData->audio_in_right_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_left_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_left_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_left_8_connected = JBox_GetBoolean(audio_in_left_8_connected) != 0;
                    WriteDebug("Audio Input Left 8 Connected: %s\n", bool_names[curData->audio_in_left_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_right_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_right_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_right_8_connected = JBox_GetBoolean(audio_in_right_8_connected) != 0;
                    WriteDebug("Audio Input Right 8 Connected: %s\n", bool_names[curData->audio_in_right_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_frequency_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_frequency_connected = JBox_GetBoolean(audio_in_frequency_connected) != 0;
                    WriteDebug("Audio Input Frequency Connected: %s\n", bool_names[curData->audio_in_frequency_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_resonance");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_resonance_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_resonance_connected = JBox_GetBoolean(audio_in_resonance_connected) != 0;
                    WriteDebug("Audio Input Resonance Connected: %s\n", bool_names[curData->audio_in_resonance_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Left 1 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_left_1_buffer = value;
                    myBuffers->audio_out_left_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Right 1 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_right_1_buffer = value;
                    myBuffers->audio_out_right_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Left 2 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_left_2_buffer = value;
                    myBuffers->audio_out_left_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Right 2 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_right_2_buffer = value;
                    myBuffers->audio_out_right_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Left 3 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_left_3_buffer = value;
                    myBuffers->audio_out_left_3_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Right 3 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_right_3_buffer = value;
                    myBuffers->audio_out_right_3_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Left 4 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_left_4_buffer = value;
                    myBuffers->audio_out_left_4_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Right 4 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_right_4_buffer = value;
                    myBuffers->audio_out_right_4_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Left 5 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_left_5_buffer = value;
                    myBuffers->audio_out_left_5_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Right 5 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_right_5_buffer = value;
                    myBuffers->audio_out_right_5_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Left 6 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_left_6_buffer = value;
                    myBuffers->audio_out_left_6_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Right 6 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_right_6_buffer = value;
                    myBuffers->audio_out_right_6_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Left 7 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_left_7_buffer = value;
                    myBuffers->audio_out_left_7_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Right 7 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_right_7_buffer = value;
                    myBuffers->audio_out_right_7_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Left 8 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_left_8_buffer = value;
                    myBuffers->audio_out_left_8_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Right 8 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_right_8_buffer = value;
                    myBuffers->audio_out_right_8_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_left_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_left_1_connected = JBox_GetBoolean(audio_out_left_1_connected) != 0;
                    WriteDebug("Audio Output Left 1 Connected: %s\n", bool_names[curData->audio_out_left_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_right_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_right_1_connected = JBox_GetBoolean(audio_out_right_1_connected) != 0;
                    WriteDebug("Audio Output Right 1 Connected: %s\n", bool_names[curData->audio_out_right_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_left_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_left_2_connected = JBox_GetBoolean(audio_out_left_2_connected) != 0;
                    WriteDebug("Audio Output Left 2 Connected: %s\n", bool_names[curData->audio_out_left_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_right_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_right_2_connected = JBox_GetBoolean(audio_out_right_2_connected) != 0;
                    WriteDebug("Audio Output Right 2 Connected: %s\n", bool_names[curData->audio_out_right_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_left_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_left_3_connected = JBox_GetBoolean(audio_out_left_3_connected) != 0;
                    WriteDebug("Audio Output Left 3 Connected: %s\n", bool_names[curData->audio_out_left_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_right_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_right_3_connected = JBox_GetBoolean(audio_out_right_3_connected) != 0;
                    WriteDebug("Audio Output Right 3 Connected: %s\n", bool_names[curData->audio_out_right_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_left_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_left_4_connected = JBox_GetBoolean(audio_out_left_4_connected) != 0;
                    WriteDebug("Audio Output Left 4 Connected: %s\n", bool_names[curData->audio_out_left_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_right_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_right_4_connected = JBox_GetBoolean(audio_out_right_4_connected) != 0;
                    WriteDebug("Audio Output Right 4 Connected: %s\n", bool_names[curData->audio_out_right_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_left_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_left_5_connected = JBox_GetBoolean(audio_out_left_5_connected) != 0;
                    WriteDebug("Audio Output Left 5 Connected: %s\n", bool_names[curData->audio_out_left_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_right_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_right_5_connected = JBox_GetBoolean(audio_out_right_5_connected) != 0;
                    WriteDebug("Audio Output Right 5 Connected: %s\n", bool_names[curData->audio_out_right_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_left_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_left_6_connected = JBox_GetBoolean(audio_out_left_6_connected) != 0;
                    WriteDebug("Audio Output Left 6 Connected: %s\n", bool_names[curData->audio_out_left_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_right_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_right_6_connected = JBox_GetBoolean(audio_out_right_6_connected) != 0;
                    WriteDebug("Audio Output Right 6 Connected: %s\n", bool_names[curData->audio_out_right_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_left_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_left_7_connected = JBox_GetBoolean(audio_out_left_7_connected) != 0;
                    WriteDebug("Audio Output Left 7 Connected: %s\n", bool_names[curData->audio_out_left_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_right_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_right_7_connected = JBox_GetBoolean(audio_out_right_7_connected) != 0;
                    WriteDebug("Audio Output Right 7 Connected: %s\n", bool_names[curData->audio_out_right_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_left_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_left_8_connected = JBox_GetBoolean(audio_out_left_8_connected) != 0;
                    WriteDebug("Audio Output Left 8 Connected: %s\n", bool_names[curData->audio_out_left_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_right_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_right_8_connected = JBox_GetBoolean(audio_out_right_8_connected) != 0;
                    WriteDebug("Audio Output Right 8 Connected: %s\n", bool_names[curData->audio_out_right_8_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Left 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Right 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Left 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Right 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Left 3 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Right 3 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Left 4 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Right 4 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Left 5 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Right 5 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Left 6 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Right 6 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Left 7 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Right 7 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_left_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Left 8 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_right_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Right 8 DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_1_value = (double)JBox_GetNumber(cv_in_envelope_1_value);
                    if (curData->cv_in_envelope_1_value > 1.0) curData->cv_in_envelope_1_value = 1.0;
                    if (curData->cv_in_envelope_1_value < -1.0) curData->cv_in_envelope_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_2_value = (double)JBox_GetNumber(cv_in_envelope_2_value);
                    if (curData->cv_in_envelope_2_value > 1.0) curData->cv_in_envelope_2_value = 1.0;
                    if (curData->cv_in_envelope_2_value < -1.0) curData->cv_in_envelope_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_3_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_3_value = (double)JBox_GetNumber(cv_in_envelope_3_value);
                    if (curData->cv_in_envelope_3_value > 1.0) curData->cv_in_envelope_3_value = 1.0;
                    if (curData->cv_in_envelope_3_value < -1.0) curData->cv_in_envelope_3_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_4_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_4_value = (double)JBox_GetNumber(cv_in_envelope_4_value);
                    if (curData->cv_in_envelope_4_value > 1.0) curData->cv_in_envelope_4_value = 1.0;
                    if (curData->cv_in_envelope_4_value < -1.0) curData->cv_in_envelope_4_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_5_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_5_value = (double)JBox_GetNumber(cv_in_envelope_5_value);
                    if (curData->cv_in_envelope_5_value > 1.0) curData->cv_in_envelope_5_value = 1.0;
                    if (curData->cv_in_envelope_5_value < -1.0) curData->cv_in_envelope_5_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_6_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_6_value = (double)JBox_GetNumber(cv_in_envelope_6_value);
                    if (curData->cv_in_envelope_6_value > 1.0) curData->cv_in_envelope_6_value = 1.0;
                    if (curData->cv_in_envelope_6_value < -1.0) curData->cv_in_envelope_6_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_7_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_7_value = (double)JBox_GetNumber(cv_in_envelope_7_value);
                    if (curData->cv_in_envelope_7_value > 1.0) curData->cv_in_envelope_7_value = 1.0;
                    if (curData->cv_in_envelope_7_value < -1.0) curData->cv_in_envelope_7_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_8_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_8_value = (double)JBox_GetNumber(cv_in_envelope_8_value);
                    if (curData->cv_in_envelope_8_value > 1.0) curData->cv_in_envelope_8_value = 1.0;
                    if (curData->cv_in_envelope_8_value < -1.0) curData->cv_in_envelope_8_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_frequency_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_frequency_value = (double)JBox_GetNumber(cv_in_frequency_value);
                    if (curData->cv_in_frequency_value > 1.0) curData->cv_in_frequency_value = 1.0;
                    if (curData->cv_in_frequency_value < -1.0) curData->cv_in_frequency_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_resonance");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_resonance_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_resonance_value = (double)JBox_GetNumber(cv_in_resonance_value);
                    if (curData->cv_in_resonance_value > 1.0) curData->cv_in_resonance_value = 1.0;
                    if (curData->cv_in_resonance_value < -1.0) curData->cv_in_resonance_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_value = (double)JBox_GetNumber(cv_in_note_value);
                    if (curData->cv_in_note_value > 1.0) curData->cv_in_note_value = 1.0;
                    if (curData->cv_in_note_value < -1.0) curData->cv_in_note_value = -1.0;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_1_connected = JBox_GetBoolean(cv_in_envelope_1_connected) != 0;
                    WriteDebug("CV Input Envelope 1 Connected: %s\n", bool_names[curData->cv_in_envelope_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_2_connected = JBox_GetBoolean(cv_in_envelope_2_connected) != 0;
                    WriteDebug("CV Input Envelope 2 Connected: %s\n", bool_names[curData->cv_in_envelope_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_3_connected = JBox_GetBoolean(cv_in_envelope_3_connected) != 0;
                    WriteDebug("CV Input Envelope 3 Connected: %s\n", bool_names[curData->cv_in_envelope_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_4_connected = JBox_GetBoolean(cv_in_envelope_4_connected) != 0;
                    WriteDebug("CV Input Envelope 4 Connected: %s\n", bool_names[curData->cv_in_envelope_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_5_connected = JBox_GetBoolean(cv_in_envelope_5_connected) != 0;
                    WriteDebug("CV Input Envelope 5 Connected: %s\n", bool_names[curData->cv_in_envelope_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_6_connected = JBox_GetBoolean(cv_in_envelope_6_connected) != 0;
                    WriteDebug("CV Input Envelope 6 Connected: %s\n", bool_names[curData->cv_in_envelope_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_7_connected = JBox_GetBoolean(cv_in_envelope_7_connected) != 0;
                    WriteDebug("CV Input Envelope 7 Connected: %s\n", bool_names[curData->cv_in_envelope_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_envelope_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_envelope_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_envelope_8_connected = JBox_GetBoolean(cv_in_envelope_8_connected) != 0;
                    WriteDebug("CV Input Envelope 8 Connected: %s\n", bool_names[curData->cv_in_envelope_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_frequency");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_frequency_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_frequency_connected = JBox_GetBoolean(cv_in_frequency_connected) != 0;
                    WriteDebug("CV Input Frequency Connected: %s\n", bool_names[curData->cv_in_frequency_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_resonance");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_resonance_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_resonance_connected = JBox_GetBoolean(cv_in_resonance_connected) != 0;
                    WriteDebug("CV Input Resonance Connected: %s\n", bool_names[curData->cv_in_resonance_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_connected = JBox_GetBoolean(cv_in_note_connected) != 0;
                    WriteDebug("CV Input Note Connected: %s\n", bool_names[curData->cv_in_note_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note Thru Value!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_thru_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_thru_connected = JBox_GetBoolean(cv_out_note_thru_connected) != 0;
                    WriteDebug("CV Output Note Thru Connected: %s\n", bool_names[curData->cv_out_note_thru_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note Thru DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else {
                TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
                TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "builtin_onoffbypass");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    if (!myInstance->crossfade) {
                        // Swap Data
                        data_t *swapData = prevData;
                        prevData = curData;
                        curData = swapData;
                        // Swap DSP
                        dsp_t *swapDSP = prevDSP;
                        prevDSP = curDSP;
                        curDSP = swapDSP;
                        // Initialize
                        curData->copy(prevData);
                        curDSP->init(prevDSP);
                        // Start cross fade
                        myInstance->crossfade = true;
                        myInstance->crossfade_counter = 0.0;
                        myInstance->crossfade_increment = (double)100;
                    }
                    TJBox_Value onoffbypass = iPropertyDiffs[i].fCurrentValue;
                    curData->onoffbypass = (int)JBox_GetNumber(onoffbypass);
                    WriteDebug("onoffbypass: %s\n", onoffbypass_names[curData->onoffbypass]);
                }
                else {
                    WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
                }
            }
        }
    }
    curData->frequency_with_cv = curData->frequency;
    curData->resonance_with_cv = curData->resonance;
    // Apply CV In
    if (curData->cv_in_frequency_connected) {
        if (curData->cv_in_frequency_value > 0) {
            curData->frequency_with_cv += curData->cv_in_frequency_value*(1 - curData->frequency_with_cv);
        }
        else {
            curData->frequency_with_cv += curData->cv_in_frequency_value*curData->frequency_with_cv;
        }
    }
    if (curData->cv_in_resonance_connected) {
        if (curData->cv_in_resonance_value > 0) {
            curData->resonance_with_cv += curData->cv_in_resonance_value*(1 - curData->resonance_with_cv);
        }
        else {
            curData->resonance_with_cv += curData->cv_in_resonance_value*curData->resonance_with_cv;
        }
    }
    // Unfiltered Values
    curData->audio_in_frequency_trim_value = (double)(0 + 127*curData->audio_in_frequency_trim);
    curData->audio_in_resonance_trim_value = (double)(0 + 127*curData->audio_in_resonance_trim);
    // Get Buffer Data
    if (curData->audio_in_left_1_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_left_1_buffer, 0, myBuffers->audio_in_left_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_1_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_left_1_buffer, 0, myBuffers->audio_in_left_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_1_samples_prev);
        }
    }
    if (curData->audio_in_right_1_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_right_1_buffer, 0, myBuffers->audio_in_right_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_1_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_right_1_buffer, 0, myBuffers->audio_in_right_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_1_samples_prev);
        }
    }
    if (curData->audio_in_left_2_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_left_2_buffer, 0, myBuffers->audio_in_left_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_2_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_left_2_buffer, 0, myBuffers->audio_in_left_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_2_samples_prev);
        }
    }
    if (curData->audio_in_right_2_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_right_2_buffer, 0, myBuffers->audio_in_right_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_2_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_right_2_buffer, 0, myBuffers->audio_in_right_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_2_samples_prev);
        }
    }
    if (curData->audio_in_left_3_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_left_3_buffer, 0, myBuffers->audio_in_left_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_3_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_left_3_buffer, 0, myBuffers->audio_in_left_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_3_samples_prev);
        }
    }
    if (curData->audio_in_right_3_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_right_3_buffer, 0, myBuffers->audio_in_right_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_3_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_right_3_buffer, 0, myBuffers->audio_in_right_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_3_samples_prev);
        }
    }
    if (curData->audio_in_left_4_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_left_4_buffer, 0, myBuffers->audio_in_left_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_4_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_left_4_buffer, 0, myBuffers->audio_in_left_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_4_samples_prev);
        }
    }
    if (curData->audio_in_right_4_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_right_4_buffer, 0, myBuffers->audio_in_right_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_4_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_right_4_buffer, 0, myBuffers->audio_in_right_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_4_samples_prev);
        }
    }
    if (curData->audio_in_left_5_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_left_5_buffer, 0, myBuffers->audio_in_left_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_5_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_left_5_buffer, 0, myBuffers->audio_in_left_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_5_samples_prev);
        }
    }
    if (curData->audio_in_right_5_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_right_5_buffer, 0, myBuffers->audio_in_right_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_5_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_right_5_buffer, 0, myBuffers->audio_in_right_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_5_samples_prev);
        }
    }
    if (curData->audio_in_left_6_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_left_6_buffer, 0, myBuffers->audio_in_left_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_6_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_left_6_buffer, 0, myBuffers->audio_in_left_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_6_samples_prev);
        }
    }
    if (curData->audio_in_right_6_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_right_6_buffer, 0, myBuffers->audio_in_right_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_6_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_right_6_buffer, 0, myBuffers->audio_in_right_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_6_samples_prev);
        }
    }
    if (curData->audio_in_left_7_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_left_7_buffer, 0, myBuffers->audio_in_left_7_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_7_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_left_7_buffer, 0, myBuffers->audio_in_left_7_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_7_samples_prev);
        }
    }
    if (curData->audio_in_right_7_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_right_7_buffer, 0, myBuffers->audio_in_right_7_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_7_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_right_7_buffer, 0, myBuffers->audio_in_right_7_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_7_samples_prev);
        }
    }
    if (curData->audio_in_left_8_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_left_8_buffer, 0, myBuffers->audio_in_left_8_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_8_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_left_8_buffer, 0, myBuffers->audio_in_left_8_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_left_8_samples_prev);
        }
    }
    if (curData->audio_in_right_8_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_right_8_buffer, 0, myBuffers->audio_in_right_8_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_8_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_right_8_buffer, 0, myBuffers->audio_in_right_8_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_right_8_samples_prev);
        }
    }
    if (curData->audio_in_frequency_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_frequency_buffer, 0, myBuffers->audio_in_frequency_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_frequency_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_frequency_buffer, 0, myBuffers->audio_in_frequency_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_frequency_samples_prev);
        }
    }
    if (curData->audio_in_resonance_connected && (curData->onoffbypass != 0 || myInstance->crossfade_counter != curData->system_sample_rate)) {
        JBox_GetDSPBufferData(myBuffers->audio_in_resonance_buffer, 0, myBuffers->audio_in_resonance_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_resonance_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_resonance_buffer, 0, myBuffers->audio_in_resonance_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_resonance_samples_prev);
        }
    }
    // DSP Processing
    TJBox_AudioSample *in_samples[] = {
        myBuffers->audio_in_left_1_samples,
        myBuffers->audio_in_right_1_samples,
        myBuffers->audio_in_left_2_samples,
        myBuffers->audio_in_right_2_samples,
        myBuffers->audio_in_left_3_samples,
        myBuffers->audio_in_right_3_samples,
        myBuffers->audio_in_left_4_samples,
        myBuffers->audio_in_right_4_samples,
        myBuffers->audio_in_left_5_samples,
        myBuffers->audio_in_right_5_samples,
        myBuffers->audio_in_left_6_samples,
        myBuffers->audio_in_right_6_samples,
        myBuffers->audio_in_left_7_samples,
        myBuffers->audio_in_right_7_samples,
        myBuffers->audio_in_left_8_samples,
        myBuffers->audio_in_right_8_samples,
        myBuffers->audio_in_frequency_samples,
        myBuffers->audio_in_resonance_samples,
    };
    TJBox_AudioSample *out_samples[] = {
        myBuffers->audio_out_left_1_samples,
        myBuffers->audio_out_right_1_samples,
        myBuffers->audio_out_left_2_samples,
        myBuffers->audio_out_right_2_samples,
        myBuffers->audio_out_left_3_samples,
        myBuffers->audio_out_right_3_samples,
        myBuffers->audio_out_left_4_samples,
        myBuffers->audio_out_right_4_samples,
        myBuffers->audio_out_left_5_samples,
        myBuffers->audio_out_right_5_samples,
        myBuffers->audio_out_left_6_samples,
        myBuffers->audio_out_right_6_samples,
        myBuffers->audio_out_left_7_samples,
        myBuffers->audio_out_right_7_samples,
        myBuffers->audio_out_left_8_samples,
        myBuffers->audio_out_right_8_samples,
    };
    curDSP->process(in_samples, out_samples, BATCH_SIZE);
    if (myInstance->crossfade) {
        // cross fade
        TJBox_AudioSample *in_samples_prev[] = {
            myBuffers->audio_in_left_1_samples_prev,
            myBuffers->audio_in_right_1_samples_prev,
            myBuffers->audio_in_left_2_samples_prev,
            myBuffers->audio_in_right_2_samples_prev,
            myBuffers->audio_in_left_3_samples_prev,
            myBuffers->audio_in_right_3_samples_prev,
            myBuffers->audio_in_left_4_samples_prev,
            myBuffers->audio_in_right_4_samples_prev,
            myBuffers->audio_in_left_5_samples_prev,
            myBuffers->audio_in_right_5_samples_prev,
            myBuffers->audio_in_left_6_samples_prev,
            myBuffers->audio_in_right_6_samples_prev,
            myBuffers->audio_in_left_7_samples_prev,
            myBuffers->audio_in_right_7_samples_prev,
            myBuffers->audio_in_left_8_samples_prev,
            myBuffers->audio_in_right_8_samples_prev,
            myBuffers->audio_in_frequency_samples_prev,
            myBuffers->audio_in_resonance_samples_prev,
        };
        TJBox_AudioSample *out_samples_prev[] = {
            myBuffers->audio_out_left_1_samples_prev,
            myBuffers->audio_out_right_1_samples_prev,
            myBuffers->audio_out_left_2_samples_prev,
            myBuffers->audio_out_right_2_samples_prev,
            myBuffers->audio_out_left_3_samples_prev,
            myBuffers->audio_out_right_3_samples_prev,
            myBuffers->audio_out_left_4_samples_prev,
            myBuffers->audio_out_right_4_samples_prev,
            myBuffers->audio_out_left_5_samples_prev,
            myBuffers->audio_out_right_5_samples_prev,
            myBuffers->audio_out_left_6_samples_prev,
            myBuffers->audio_out_right_6_samples_prev,
            myBuffers->audio_out_left_7_samples_prev,
            myBuffers->audio_out_right_7_samples_prev,
            myBuffers->audio_out_left_8_samples_prev,
            myBuffers->audio_out_right_8_samples_prev,
        };
        prevDSP->process(in_samples_prev, out_samples_prev, BATCH_SIZE);
        for (int i = 0; i < BATCH_SIZE; i++) {
            double cross_fader = (double)myInstance->crossfade_counter/curData->system_sample_rate;
            myBuffers->audio_out_left_1_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_left_1_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_left_1_samples_prev[i]);
            myBuffers->audio_out_right_1_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_right_1_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_right_1_samples_prev[i]);
            myBuffers->audio_out_left_2_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_left_2_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_left_2_samples_prev[i]);
            myBuffers->audio_out_right_2_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_right_2_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_right_2_samples_prev[i]);
            myBuffers->audio_out_left_3_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_left_3_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_left_3_samples_prev[i]);
            myBuffers->audio_out_right_3_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_right_3_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_right_3_samples_prev[i]);
            myBuffers->audio_out_left_4_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_left_4_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_left_4_samples_prev[i]);
            myBuffers->audio_out_right_4_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_right_4_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_right_4_samples_prev[i]);
            myBuffers->audio_out_left_5_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_left_5_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_left_5_samples_prev[i]);
            myBuffers->audio_out_right_5_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_right_5_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_right_5_samples_prev[i]);
            myBuffers->audio_out_left_6_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_left_6_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_left_6_samples_prev[i]);
            myBuffers->audio_out_right_6_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_right_6_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_right_6_samples_prev[i]);
            myBuffers->audio_out_left_7_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_left_7_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_left_7_samples_prev[i]);
            myBuffers->audio_out_right_7_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_right_7_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_right_7_samples_prev[i]);
            myBuffers->audio_out_left_8_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_left_8_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_left_8_samples_prev[i]);
            myBuffers->audio_out_right_8_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_right_8_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_right_8_samples_prev[i]);
            if (myInstance->crossfade_counter < curData->system_sample_rate) {
                myInstance->crossfade_counter += myInstance->crossfade_increment;
            }
        }
        if (myInstance->crossfade_counter >= curData->system_sample_rate) {
            myInstance->crossfade = false;
        }
    }
    // Silence Detection
    bool audio_out_left_1_silent = true;
    for (int i = 0; i < myBuffers->audio_out_left_1_sample_count; i++) {
        if (myBuffers->audio_out_left_1_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_left_1_samples[i] > kJBox_SilentThreshold) {
            audio_out_left_1_silent = false;
            break;
        }
    }
    if (!audio_out_left_1_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_left_1_buffer, 0, myBuffers->audio_out_left_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_left_1_samples);
    }
    bool audio_out_right_1_silent = true;
    for (int i = 0; i < myBuffers->audio_out_right_1_sample_count; i++) {
        if (myBuffers->audio_out_right_1_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_right_1_samples[i] > kJBox_SilentThreshold) {
            audio_out_right_1_silent = false;
            break;
        }
    }
    if (!audio_out_right_1_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_right_1_buffer, 0, myBuffers->audio_out_right_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_right_1_samples);
    }
    bool audio_out_left_2_silent = true;
    for (int i = 0; i < myBuffers->audio_out_left_2_sample_count; i++) {
        if (myBuffers->audio_out_left_2_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_left_2_samples[i] > kJBox_SilentThreshold) {
            audio_out_left_2_silent = false;
            break;
        }
    }
    if (!audio_out_left_2_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_left_2_buffer, 0, myBuffers->audio_out_left_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_left_2_samples);
    }
    bool audio_out_right_2_silent = true;
    for (int i = 0; i < myBuffers->audio_out_right_2_sample_count; i++) {
        if (myBuffers->audio_out_right_2_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_right_2_samples[i] > kJBox_SilentThreshold) {
            audio_out_right_2_silent = false;
            break;
        }
    }
    if (!audio_out_right_2_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_right_2_buffer, 0, myBuffers->audio_out_right_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_right_2_samples);
    }
    bool audio_out_left_3_silent = true;
    for (int i = 0; i < myBuffers->audio_out_left_3_sample_count; i++) {
        if (myBuffers->audio_out_left_3_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_left_3_samples[i] > kJBox_SilentThreshold) {
            audio_out_left_3_silent = false;
            break;
        }
    }
    if (!audio_out_left_3_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_left_3_buffer, 0, myBuffers->audio_out_left_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_left_3_samples);
    }
    bool audio_out_right_3_silent = true;
    for (int i = 0; i < myBuffers->audio_out_right_3_sample_count; i++) {
        if (myBuffers->audio_out_right_3_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_right_3_samples[i] > kJBox_SilentThreshold) {
            audio_out_right_3_silent = false;
            break;
        }
    }
    if (!audio_out_right_3_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_right_3_buffer, 0, myBuffers->audio_out_right_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_right_3_samples);
    }
    bool audio_out_left_4_silent = true;
    for (int i = 0; i < myBuffers->audio_out_left_4_sample_count; i++) {
        if (myBuffers->audio_out_left_4_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_left_4_samples[i] > kJBox_SilentThreshold) {
            audio_out_left_4_silent = false;
            break;
        }
    }
    if (!audio_out_left_4_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_left_4_buffer, 0, myBuffers->audio_out_left_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_left_4_samples);
    }
    bool audio_out_right_4_silent = true;
    for (int i = 0; i < myBuffers->audio_out_right_4_sample_count; i++) {
        if (myBuffers->audio_out_right_4_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_right_4_samples[i] > kJBox_SilentThreshold) {
            audio_out_right_4_silent = false;
            break;
        }
    }
    if (!audio_out_right_4_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_right_4_buffer, 0, myBuffers->audio_out_right_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_right_4_samples);
    }
    bool audio_out_left_5_silent = true;
    for (int i = 0; i < myBuffers->audio_out_left_5_sample_count; i++) {
        if (myBuffers->audio_out_left_5_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_left_5_samples[i] > kJBox_SilentThreshold) {
            audio_out_left_5_silent = false;
            break;
        }
    }
    if (!audio_out_left_5_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_left_5_buffer, 0, myBuffers->audio_out_left_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_left_5_samples);
    }
    bool audio_out_right_5_silent = true;
    for (int i = 0; i < myBuffers->audio_out_right_5_sample_count; i++) {
        if (myBuffers->audio_out_right_5_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_right_5_samples[i] > kJBox_SilentThreshold) {
            audio_out_right_5_silent = false;
            break;
        }
    }
    if (!audio_out_right_5_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_right_5_buffer, 0, myBuffers->audio_out_right_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_right_5_samples);
    }
    bool audio_out_left_6_silent = true;
    for (int i = 0; i < myBuffers->audio_out_left_6_sample_count; i++) {
        if (myBuffers->audio_out_left_6_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_left_6_samples[i] > kJBox_SilentThreshold) {
            audio_out_left_6_silent = false;
            break;
        }
    }
    if (!audio_out_left_6_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_left_6_buffer, 0, myBuffers->audio_out_left_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_left_6_samples);
    }
    bool audio_out_right_6_silent = true;
    for (int i = 0; i < myBuffers->audio_out_right_6_sample_count; i++) {
        if (myBuffers->audio_out_right_6_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_right_6_samples[i] > kJBox_SilentThreshold) {
            audio_out_right_6_silent = false;
            break;
        }
    }
    if (!audio_out_right_6_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_right_6_buffer, 0, myBuffers->audio_out_right_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_right_6_samples);
    }
    bool audio_out_left_7_silent = true;
    for (int i = 0; i < myBuffers->audio_out_left_7_sample_count; i++) {
        if (myBuffers->audio_out_left_7_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_left_7_samples[i] > kJBox_SilentThreshold) {
            audio_out_left_7_silent = false;
            break;
        }
    }
    if (!audio_out_left_7_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_left_7_buffer, 0, myBuffers->audio_out_left_7_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_left_7_samples);
    }
    bool audio_out_right_7_silent = true;
    for (int i = 0; i < myBuffers->audio_out_right_7_sample_count; i++) {
        if (myBuffers->audio_out_right_7_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_right_7_samples[i] > kJBox_SilentThreshold) {
            audio_out_right_7_silent = false;
            break;
        }
    }
    if (!audio_out_right_7_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_right_7_buffer, 0, myBuffers->audio_out_right_7_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_right_7_samples);
    }
    bool audio_out_left_8_silent = true;
    for (int i = 0; i < myBuffers->audio_out_left_8_sample_count; i++) {
        if (myBuffers->audio_out_left_8_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_left_8_samples[i] > kJBox_SilentThreshold) {
            audio_out_left_8_silent = false;
            break;
        }
    }
    if (!audio_out_left_8_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_left_8_buffer, 0, myBuffers->audio_out_left_8_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_left_8_samples);
    }
    bool audio_out_right_8_silent = true;
    for (int i = 0; i < myBuffers->audio_out_right_8_sample_count; i++) {
        if (myBuffers->audio_out_right_8_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_right_8_samples[i] > kJBox_SilentThreshold) {
            audio_out_right_8_silent = false;
            break;
        }
    }
    if (!audio_out_right_8_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_right_8_buffer, 0, myBuffers->audio_out_right_8_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_right_8_samples);
    }
    bool outDiff = false;
    // Write RT Owner
    if (curOutputs->seconds != prevOutputs->seconds) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->seconds > 1) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[seconds], 1);
        }
        else if (curOutputs->seconds < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[seconds], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[seconds], curOutputs->seconds);
        }
        outDiff = true;
    }
    // Write CV Output
    if (curData->cv_out_note_thru_connected) {
        if (curOutputs->cv_out_note_thru != prevOutputs->cv_out_note_thru) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_thru);
            outDiff = true;
        }
    }
    if (outDiff) {
        // Update previous outputs
        prevOutputs->copy(curOutputs);
    }
    // Store Data pointers
    myInstance->data_cur = curData;
    myInstance->data_prev = prevData;
    myInstance->outputs_cur = curOutputs;
    myInstance->outputs_prev = prevOutputs;
    // Store DSP pointers
    myInstance->dsp_cur = curDSP;
    myInstance->dsp_prev = prevDSP;
}


