// F-16 Analog Filter Outputs
// Copyright 2013 Blamsoft, Inc.
class outputs_t {
public:
    // custom_properties
    double seconds;
    // cv out values
    double cv_out_note_thru;
    // constructor
    outputs_t(void) :
        seconds(0.0),
        cv_out_note_thru(0.0)
    {}
    // copy
    void copy(outputs_t *newData) {
        seconds = newData->seconds;
        cv_out_note_thru = newData->cv_out_note_thru;
    }
};


