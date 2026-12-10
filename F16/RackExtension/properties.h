// F-16 Analog Filter Properties
// Copyright 2013 Blamsoft, Inc.
#define AUDIO_IN_LEFT_1 0
#define AUDIO_IN_RIGHT_1 1
#define AUDIO_IN_LEFT_2 2
#define AUDIO_IN_RIGHT_2 3
#define AUDIO_IN_LEFT_3 4
#define AUDIO_IN_RIGHT_3 5
#define AUDIO_IN_LEFT_4 6
#define AUDIO_IN_RIGHT_4 7
#define AUDIO_IN_LEFT_5 8
#define AUDIO_IN_RIGHT_5 9
#define AUDIO_IN_LEFT_6 10
#define AUDIO_IN_RIGHT_6 11
#define AUDIO_IN_LEFT_7 12
#define AUDIO_IN_RIGHT_7 13
#define AUDIO_IN_LEFT_8 14
#define AUDIO_IN_RIGHT_8 15
#define AUDIO_IN_FREQUENCY 16
#define AUDIO_IN_RESONANCE 17
#define AUDIO_OUT_LEFT_1 0
#define AUDIO_OUT_RIGHT_1 1
#define AUDIO_OUT_LEFT_2 2
#define AUDIO_OUT_RIGHT_2 3
#define AUDIO_OUT_LEFT_3 4
#define AUDIO_OUT_RIGHT_3 5
#define AUDIO_OUT_LEFT_4 6
#define AUDIO_OUT_RIGHT_4 7
#define AUDIO_OUT_LEFT_5 8
#define AUDIO_OUT_RIGHT_5 9
#define AUDIO_OUT_LEFT_6 10
#define AUDIO_OUT_RIGHT_6 11
#define AUDIO_OUT_LEFT_7 12
#define AUDIO_OUT_RIGHT_7 13
#define AUDIO_OUT_LEFT_8 14
#define AUDIO_OUT_RIGHT_8 15
#define ONOFFBYPASS_MIN 0
#define ONOFFBYPASS_MAX 2
#define ONOFFBYPASS_OFF 0
#define ONOFFBYPASS_ON 1
#define ONOFFBYPASS_BYPASS 2
#define MODE_MIN 0
#define MODE_MAX 15
#define MODE_1_POLE_LOW 0
#define MODE_2_POLE_LOW 1
#define MODE_3_POLE_LOW 2
#define MODE_4_POLE_LOW 3
#define MODE_1_POLE_HIGH 4
#define MODE_2_POLE_HIGH 5
#define MODE_3_POLE_HIGH 6
#define MODE_4_POLE_HIGH 7
#define MODE_2_POLE_BAND 8
#define MODE_4_POLE_BAND 9
#define MODE_2_POLE_NOTCH 10
#define MODE_3_POLE_PHASE 11
#define MODE_2_HIGH_1_LOW 12
#define MODE_3_HIGH_1_LOW 13
#define MODE_2_NOTCH_1_LOW 14
#define MODE_3_PHASE_1_LOW 15
#define DISPLAY_MODE_MIN 0
#define DISPLAY_MODE_MAX 1
#define DISPLAY_MODE_DECADES 0
#define DISPLAY_MODE_OCTAVES 1
#define ENVELOPE_AMOUNT_MIN -5
#define ENVELOPE_AMOUNT_MAX 5
#define NOTE_AMOUNT_MAX 1
#define RESONANCE_MAX 10
#define COMPENSATION_MAX 1
#define DRIVE_MIN -24
#define DRIVE_MAX 24
#define OUTPUT_MIN -24
#define OUTPUT_MAX 24
#define MIX_MAX 100
#define QUALITY_MIN 0
#define QUALITY_MAX 1
#define QUALITY_NORMAL 0
#define QUALITY_HIGH 1
#define AUDIO_IN_FREQUENCY_TRIM_MAX 127
#define AUDIO_IN_RESONANCE_TRIM_MAX 127

class data_t {
private:
    int counter;
public:
    // environment
    int master_tune;
    double master_tune_value;
    int system_sample_rate;
    // transport
    double tempo;
    // custom_properties
    int onoffbypass;
    int mode;
    int display_mode;
    double frequency;
    double envelope_amount;
    double note_amount;
    double resonance;
    double compensation;
    double drive;
    double output;
    double mix;
    int quality;
    double audio_in_frequency_trim;
    double audio_in_resonance_trim;
    // connections
    bool audio_in_left_1_connected;
    bool audio_in_right_1_connected;
    bool audio_in_left_2_connected;
    bool audio_in_right_2_connected;
    bool audio_in_left_3_connected;
    bool audio_in_right_3_connected;
    bool audio_in_left_4_connected;
    bool audio_in_right_4_connected;
    bool audio_in_left_5_connected;
    bool audio_in_right_5_connected;
    bool audio_in_left_6_connected;
    bool audio_in_right_6_connected;
    bool audio_in_left_7_connected;
    bool audio_in_right_7_connected;
    bool audio_in_left_8_connected;
    bool audio_in_right_8_connected;
    bool audio_in_frequency_connected;
    bool audio_in_resonance_connected;
    bool audio_out_left_1_connected;
    bool audio_out_right_1_connected;
    bool audio_out_left_2_connected;
    bool audio_out_right_2_connected;
    bool audio_out_left_3_connected;
    bool audio_out_right_3_connected;
    bool audio_out_left_4_connected;
    bool audio_out_right_4_connected;
    bool audio_out_left_5_connected;
    bool audio_out_right_5_connected;
    bool audio_out_left_6_connected;
    bool audio_out_right_6_connected;
    bool audio_out_left_7_connected;
    bool audio_out_right_7_connected;
    bool audio_out_left_8_connected;
    bool audio_out_right_8_connected;
    bool cv_in_envelope_1_connected;
    bool cv_in_envelope_2_connected;
    bool cv_in_envelope_3_connected;
    bool cv_in_envelope_4_connected;
    bool cv_in_envelope_5_connected;
    bool cv_in_envelope_6_connected;
    bool cv_in_envelope_7_connected;
    bool cv_in_envelope_8_connected;
    bool cv_in_frequency_connected;
    bool cv_in_resonance_connected;
    bool cv_in_note_connected;
    bool cv_out_note_thru_connected;
    // cv in values
    double cv_in_envelope_1_value;
    double cv_in_envelope_2_value;
    double cv_in_envelope_3_value;
    double cv_in_envelope_4_value;
    double cv_in_envelope_5_value;
    double cv_in_envelope_6_value;
    double cv_in_envelope_7_value;
    double cv_in_envelope_8_value;
    double cv_in_frequency_value;
    double cv_in_resonance_value;
    double cv_in_note_value;
    // processed values
    double frequency_with_cv_filtered;
    double frequency_with_cv_value;
    double frequency_with_cv_filtered_prev;
    double envelope_amount_filtered;
    double envelope_amount_value;
    double note_amount_filtered;
    double note_amount_value;
    double resonance_with_cv_filtered;
    double resonance_with_cv_value;
    double compensation_filtered;
    double compensation_value;
    double drive_filtered;
    double drive_value;
    double output_filtered;
    double output_value;
    double mix_filtered;
    double mix_value;
    double audio_in_frequency_trim_value;
    double audio_in_resonance_trim_value;
    double cv_in_envelope_1_filtered;
    double cv_in_envelope_2_filtered;
    double cv_in_envelope_3_filtered;
    double cv_in_envelope_4_filtered;
    double cv_in_envelope_5_filtered;
    double cv_in_envelope_6_filtered;
    double cv_in_envelope_7_filtered;
    double cv_in_envelope_8_filtered;
    double frequency_with_cv;
    double resonance_with_cv;
    // constructor
    data_t(void) :
        counter(0),
        // environment
        master_tune(0),
        master_tune_value(0.0),
        system_sample_rate(44100),
        // transport
        tempo(128.0),
        // custom_properties
        onoffbypass(0),
        mode(0),
        display_mode(0),
        frequency(0.0),
        envelope_amount(0.0),
        note_amount(0.0),
        resonance(0.0),
        compensation(0.0),
        drive(0.0),
        output(0.0),
        mix(0.0),
        quality(0),
        audio_in_frequency_trim(0.0),
        audio_in_resonance_trim(0.0),
        // connections
        audio_in_left_1_connected(false),
        audio_in_right_1_connected(false),
        audio_in_left_2_connected(false),
        audio_in_right_2_connected(false),
        audio_in_left_3_connected(false),
        audio_in_right_3_connected(false),
        audio_in_left_4_connected(false),
        audio_in_right_4_connected(false),
        audio_in_left_5_connected(false),
        audio_in_right_5_connected(false),
        audio_in_left_6_connected(false),
        audio_in_right_6_connected(false),
        audio_in_left_7_connected(false),
        audio_in_right_7_connected(false),
        audio_in_left_8_connected(false),
        audio_in_right_8_connected(false),
        audio_in_frequency_connected(false),
        audio_in_resonance_connected(false),
        audio_out_left_1_connected(false),
        audio_out_right_1_connected(false),
        audio_out_left_2_connected(false),
        audio_out_right_2_connected(false),
        audio_out_left_3_connected(false),
        audio_out_right_3_connected(false),
        audio_out_left_4_connected(false),
        audio_out_right_4_connected(false),
        audio_out_left_5_connected(false),
        audio_out_right_5_connected(false),
        audio_out_left_6_connected(false),
        audio_out_right_6_connected(false),
        audio_out_left_7_connected(false),
        audio_out_right_7_connected(false),
        audio_out_left_8_connected(false),
        audio_out_right_8_connected(false),
        cv_in_envelope_1_connected(false),
        cv_in_envelope_2_connected(false),
        cv_in_envelope_3_connected(false),
        cv_in_envelope_4_connected(false),
        cv_in_envelope_5_connected(false),
        cv_in_envelope_6_connected(false),
        cv_in_envelope_7_connected(false),
        cv_in_envelope_8_connected(false),
        cv_in_frequency_connected(false),
        cv_in_resonance_connected(false),
        cv_in_note_connected(false),
        cv_out_note_thru_connected(false),
        // cv in values
        cv_in_envelope_1_value(0.0),
        cv_in_envelope_2_value(0.0),
        cv_in_envelope_3_value(0.0),
        cv_in_envelope_4_value(0.0),
        cv_in_envelope_5_value(0.0),
        cv_in_envelope_6_value(0.0),
        cv_in_envelope_7_value(0.0),
        cv_in_envelope_8_value(0.0),
        cv_in_frequency_value(0.0),
        cv_in_resonance_value(0.0),
        cv_in_note_value(0.0),
        // processed values
        frequency_with_cv_filtered(0.0),
        frequency_with_cv_value(0.0),
        frequency_with_cv_filtered_prev(-1.0),
        envelope_amount_filtered(0.0),
        envelope_amount_value(0.0),
        note_amount_filtered(0.0),
        note_amount_value(0.0),
        resonance_with_cv_filtered(0.0),
        resonance_with_cv_value(0.0),
        compensation_filtered(0.0),
        compensation_value(0.0),
        drive_filtered(0.0),
        drive_value(0.0),
        output_filtered(0.0),
        output_value(0.0),
        mix_filtered(0.0),
        mix_value(0.0),
        audio_in_frequency_trim_value(0.0),
        audio_in_resonance_trim_value(0.0),
        cv_in_envelope_1_filtered(0.0),
        cv_in_envelope_2_filtered(0.0),
        cv_in_envelope_3_filtered(0.0),
        cv_in_envelope_4_filtered(0.0),
        cv_in_envelope_5_filtered(0.0),
        cv_in_envelope_6_filtered(0.0),
        cv_in_envelope_7_filtered(0.0),
        cv_in_envelope_8_filtered(0.0),
        frequency_with_cv(0.0),
        resonance_with_cv(0.0)
    {}
    // copy
    void copy(data_t *newData) {
        master_tune = newData->master_tune;
        master_tune_value = newData->master_tune_value;
        system_sample_rate = newData->system_sample_rate;
        tempo = newData->tempo;
        onoffbypass = newData->onoffbypass;
        mode = newData->mode;
        display_mode = newData->display_mode;
        frequency = newData->frequency;
        envelope_amount = newData->envelope_amount;
        note_amount = newData->note_amount;
        resonance = newData->resonance;
        compensation = newData->compensation;
        drive = newData->drive;
        output = newData->output;
        mix = newData->mix;
        quality = newData->quality;
        audio_in_frequency_trim = newData->audio_in_frequency_trim;
        audio_in_resonance_trim = newData->audio_in_resonance_trim;
        audio_in_left_1_connected = newData->audio_in_left_1_connected;
        audio_in_right_1_connected = newData->audio_in_right_1_connected;
        audio_in_left_2_connected = newData->audio_in_left_2_connected;
        audio_in_right_2_connected = newData->audio_in_right_2_connected;
        audio_in_left_3_connected = newData->audio_in_left_3_connected;
        audio_in_right_3_connected = newData->audio_in_right_3_connected;
        audio_in_left_4_connected = newData->audio_in_left_4_connected;
        audio_in_right_4_connected = newData->audio_in_right_4_connected;
        audio_in_left_5_connected = newData->audio_in_left_5_connected;
        audio_in_right_5_connected = newData->audio_in_right_5_connected;
        audio_in_left_6_connected = newData->audio_in_left_6_connected;
        audio_in_right_6_connected = newData->audio_in_right_6_connected;
        audio_in_left_7_connected = newData->audio_in_left_7_connected;
        audio_in_right_7_connected = newData->audio_in_right_7_connected;
        audio_in_left_8_connected = newData->audio_in_left_8_connected;
        audio_in_right_8_connected = newData->audio_in_right_8_connected;
        audio_in_frequency_connected = newData->audio_in_frequency_connected;
        audio_in_resonance_connected = newData->audio_in_resonance_connected;
        audio_out_left_1_connected = newData->audio_out_left_1_connected;
        audio_out_right_1_connected = newData->audio_out_right_1_connected;
        audio_out_left_2_connected = newData->audio_out_left_2_connected;
        audio_out_right_2_connected = newData->audio_out_right_2_connected;
        audio_out_left_3_connected = newData->audio_out_left_3_connected;
        audio_out_right_3_connected = newData->audio_out_right_3_connected;
        audio_out_left_4_connected = newData->audio_out_left_4_connected;
        audio_out_right_4_connected = newData->audio_out_right_4_connected;
        audio_out_left_5_connected = newData->audio_out_left_5_connected;
        audio_out_right_5_connected = newData->audio_out_right_5_connected;
        audio_out_left_6_connected = newData->audio_out_left_6_connected;
        audio_out_right_6_connected = newData->audio_out_right_6_connected;
        audio_out_left_7_connected = newData->audio_out_left_7_connected;
        audio_out_right_7_connected = newData->audio_out_right_7_connected;
        audio_out_left_8_connected = newData->audio_out_left_8_connected;
        audio_out_right_8_connected = newData->audio_out_right_8_connected;
        cv_in_envelope_1_connected = newData->cv_in_envelope_1_connected;
        cv_in_envelope_2_connected = newData->cv_in_envelope_2_connected;
        cv_in_envelope_3_connected = newData->cv_in_envelope_3_connected;
        cv_in_envelope_4_connected = newData->cv_in_envelope_4_connected;
        cv_in_envelope_5_connected = newData->cv_in_envelope_5_connected;
        cv_in_envelope_6_connected = newData->cv_in_envelope_6_connected;
        cv_in_envelope_7_connected = newData->cv_in_envelope_7_connected;
        cv_in_envelope_8_connected = newData->cv_in_envelope_8_connected;
        cv_in_frequency_connected = newData->cv_in_frequency_connected;
        cv_in_resonance_connected = newData->cv_in_resonance_connected;
        cv_in_note_connected = newData->cv_in_note_connected;
        cv_out_note_thru_connected = newData->cv_out_note_thru_connected;
        cv_in_envelope_1_value = newData->cv_in_envelope_1_value;
        cv_in_envelope_2_value = newData->cv_in_envelope_2_value;
        cv_in_envelope_3_value = newData->cv_in_envelope_3_value;
        cv_in_envelope_4_value = newData->cv_in_envelope_4_value;
        cv_in_envelope_5_value = newData->cv_in_envelope_5_value;
        cv_in_envelope_6_value = newData->cv_in_envelope_6_value;
        cv_in_envelope_7_value = newData->cv_in_envelope_7_value;
        cv_in_envelope_8_value = newData->cv_in_envelope_8_value;
        cv_in_frequency_value = newData->cv_in_frequency_value;
        cv_in_resonance_value = newData->cv_in_resonance_value;
        cv_in_note_value = newData->cv_in_note_value;
        frequency_with_cv_filtered = newData->frequency_with_cv_filtered;
        frequency_with_cv_value = newData->frequency_with_cv_value;
        frequency_with_cv_filtered_prev = newData->frequency_with_cv_filtered_prev;
        envelope_amount_filtered = newData->envelope_amount_filtered;
        envelope_amount_value = newData->envelope_amount_value;
        note_amount_filtered = newData->note_amount_filtered;
        note_amount_value = newData->note_amount_value;
        resonance_with_cv_filtered = newData->resonance_with_cv_filtered;
        resonance_with_cv_value = newData->resonance_with_cv_value;
        compensation_filtered = newData->compensation_filtered;
        compensation_value = newData->compensation_value;
        drive_filtered = newData->drive_filtered;
        drive_value = newData->drive_value;
        output_filtered = newData->output_filtered;
        output_value = newData->output_value;
        mix_filtered = newData->mix_filtered;
        mix_value = newData->mix_value;
        audio_in_frequency_trim_value = newData->audio_in_frequency_trim_value;
        audio_in_resonance_trim_value = newData->audio_in_resonance_trim_value;
        cv_in_envelope_1_filtered = newData->cv_in_envelope_1_filtered;
        cv_in_envelope_2_filtered = newData->cv_in_envelope_2_filtered;
        cv_in_envelope_3_filtered = newData->cv_in_envelope_3_filtered;
        cv_in_envelope_4_filtered = newData->cv_in_envelope_4_filtered;
        cv_in_envelope_5_filtered = newData->cv_in_envelope_5_filtered;
        cv_in_envelope_6_filtered = newData->cv_in_envelope_6_filtered;
        cv_in_envelope_7_filtered = newData->cv_in_envelope_7_filtered;
        cv_in_envelope_8_filtered = newData->cv_in_envelope_8_filtered;
        frequency_with_cv = newData->frequency_with_cv;
        resonance_with_cv = newData->resonance_with_cv;
    }
    // tick
    void tick(int divider) {
        if (counter == 0) {
            counter = divider;
            counter--;
        }
        else {
            counter--;
            return;
        }
        // Calculate filtered properties and ranged values
        frequency_with_cv_filtered = (double)((0.05*44100.0/(double)system_sample_rate)*frequency_with_cv + (1.0 - 0.05*44100.0/(double)system_sample_rate)*frequency_with_cv_filtered);
        envelope_amount_filtered = (double)((0.01*44100.0/(double)system_sample_rate)*envelope_amount + (1.0 - 0.01*44100.0/(double)system_sample_rate)*envelope_amount_filtered);
        note_amount_filtered = (double)((0.01*44100.0/(double)system_sample_rate)*note_amount + (1.0 - 0.01*44100.0/(double)system_sample_rate)*note_amount_filtered);
        resonance_with_cv_filtered = (double)((0.05*44100.0/(double)system_sample_rate)*resonance_with_cv + (1.0 - 0.05*44100.0/(double)system_sample_rate)*resonance_with_cv_filtered);
        compensation_filtered = (double)((0.01*44100.0/(double)system_sample_rate)*compensation + (1.0 - 0.01*44100.0/(double)system_sample_rate)*compensation_filtered);
        drive_filtered = (double)((0.01*44100.0/(double)system_sample_rate)*drive + (1.0 - 0.01*44100.0/(double)system_sample_rate)*drive_filtered);
        output_filtered = (double)((0.01*44100.0/(double)system_sample_rate)*output + (1.0 - 0.01*44100.0/(double)system_sample_rate)*output_filtered);
        mix_filtered = (double)((0.01*44100.0/(double)system_sample_rate)*mix + (1.0 - 0.01*44100.0/(double)system_sample_rate)*mix_filtered);
        cv_in_envelope_1_filtered = (double)((0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_1_value + (1.0 - 0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_1_filtered);
        cv_in_envelope_2_filtered = (double)((0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_2_value + (1.0 - 0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_2_filtered);
        cv_in_envelope_3_filtered = (double)((0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_3_value + (1.0 - 0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_3_filtered);
        cv_in_envelope_4_filtered = (double)((0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_4_value + (1.0 - 0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_4_filtered);
        cv_in_envelope_5_filtered = (double)((0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_5_value + (1.0 - 0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_5_filtered);
        cv_in_envelope_6_filtered = (double)((0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_6_value + (1.0 - 0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_6_filtered);
        cv_in_envelope_7_filtered = (double)((0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_7_value + (1.0 - 0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_7_filtered);
        cv_in_envelope_8_filtered = (double)((0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_8_value + (1.0 - 0.05*44100.0/(double)system_sample_rate)*cv_in_envelope_8_filtered);
        if (frequency_with_cv_filtered != frequency_with_cv_filtered_prev) {
            frequency_with_cv_value = (double)(2*pow(10, 1 + 3*frequency_with_cv_filtered));
            frequency_with_cv_filtered_prev = frequency_with_cv_filtered;
        }
        envelope_amount_value = (double)(-5 + 10*envelope_amount_filtered);
        note_amount_value = (double)(0 + 1*note_amount_filtered);
        resonance_with_cv_value = (double)(0 + 10*resonance_with_cv_filtered);
        compensation_value = (double)(0 + 1*compensation_filtered);
        drive_value = (double)(-24 + 48*drive_filtered);
        output_value = (double)(-24 + 48*output_filtered);
        mix_value = (double)(0 + 100*mix_filtered);
    }
};


