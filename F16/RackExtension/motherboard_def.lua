-- F-16 Analog Filter Properties Script
-- Copyright 2013 Blamsoft, Inc.
format_version = "1.0"

custom_properties = jbox.property_set{
    document_owner = {
        properties = {
            mode = jbox.number{
                property_tag = 200,
                default = 0,
                steps = 16,
                ui_name = jbox.ui_text("Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1 POLE LOW"),
                    jbox.ui_text("2 POLE LOW"),
                    jbox.ui_text("3 POLE LOW"),
                    jbox.ui_text("4 POLE LOW"),
                    jbox.ui_text("1 POLE HIGH"),
                    jbox.ui_text("2 POLE HIGH"),
                    jbox.ui_text("3 POLE HIGH"),
                    jbox.ui_text("4 POLE HIGH"),
                    jbox.ui_text("2 POLE BAND"),
                    jbox.ui_text("4 POLE BAND"),
                    jbox.ui_text("2 POLE NOTCH"),
                    jbox.ui_text("3 POLE PHASE"),
                    jbox.ui_text("2 HIGH + 1 LOW"),
                    jbox.ui_text("3 HIGH + 1 LOW"),
                    jbox.ui_text("2 NOTCH + 1 LOW"),
                    jbox.ui_text("3 PHASE + 1 LOW"),
                },
            },
            display_mode = jbox.number{
                property_tag = 201,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Display Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Decades"),
                    jbox.ui_text("Octaves"),
                },
            },
            frequency = jbox.number{
                property_tag = 202,
                default = 0.5,
                ui_name = jbox.ui_text("Frequency"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*math.pow(10, 1 + 3*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (math.log10(gui_value/2) - 1)/3;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0"), base=1, default=true}, decimals=0}
                    },
                })
            },
            envelope_amount = jbox.number{
                property_tag = 203,
                default = 0.5,
                ui_name = jbox.ui_text("Envelope Amount"),
                ui_type = jbox.ui_linear{
                    min = -5,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            note_amount = jbox.number{
                property_tag = 204,
                default = 0,
                ui_name = jbox.ui_text("Note Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            resonance = jbox.number{
                property_tag = 205,
                default = 0,
                ui_name = jbox.ui_text("Resonance"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            compensation = jbox.number{
                property_tag = 206,
                default = 0,
                ui_name = jbox.ui_text("Compensation"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            drive = jbox.number{
                property_tag = 207,
                default = 0.5,
                ui_name = jbox.ui_text("Drive"),
                ui_type = jbox.ui_linear{
                    min = -24,
                    max = 24,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1},
                    },
                },
            },
            output = jbox.number{
                property_tag = 208,
                default = 0.5,
                ui_name = jbox.ui_text("Output"),
                ui_type = jbox.ui_linear{
                    min = -24,
                    max = 24,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1},
                    },
                },
            },
            mix = jbox.number{
                property_tag = 209,
                default = 1,
                ui_name = jbox.ui_text("Mix"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            quality = jbox.number{
                property_tag = 210,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Quality"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Normal"),
                    jbox.ui_text("High"),
                },
            },
            audio_in_frequency_trim = jbox.number{
                property_tag = 211,
                default = 1,
                ui_name = jbox.ui_text("Frequency Trim"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            audio_in_resonance_trim = jbox.number{
                property_tag = 212,
                default = 1,
                ui_name = jbox.ui_text("Resonance Trim"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
        },
    },
    rtc_owner = {
        properties = {
            instance = jbox.native_object{
                property_tag = 213,
                default = {"Instance", {}}
            },
        }
    },
    rt_owner = {
        properties = {
            seconds = jbox.number{
                property_tag = 214,
                default = 0,
                ui_name = jbox.ui_text("Seconds"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
        }
    }
}

midi_implementation_chart = {
    midi_cc_chart = {
        [4]  = "/custom_properties/mode",
        [5]  = "/custom_properties/frequency",
        [7]  = "/custom_properties/envelope_amount",
        [8]  = "/custom_properties/note_amount",
        [10]  = "/custom_properties/resonance",
        [12]  = "/custom_properties/compensation",
        [13]  = "/custom_properties/drive",
        [14]  = "/custom_properties/output",
        [15]  = "/custom_properties/mix",
    }
}

remote_implementation_chart = {
    ["/custom_properties/mode"] = { internal_name = "Mode", short_ui_name = jbox.ui_text("Mode"), shortest_ui_name = jbox.ui_text("Mode")},
    ["/custom_properties/frequency"] = { internal_name = "Frequency", short_ui_name = jbox.ui_text("Freq"), shortest_ui_name = jbox.ui_text("Freq")},
    ["/custom_properties/envelope_amount"] = { internal_name = "Envelope Amount", short_ui_name = jbox.ui_text("Env Amt"), shortest_ui_name = jbox.ui_text("EAmt")},
    ["/custom_properties/note_amount"] = { internal_name = "Note Amount", short_ui_name = jbox.ui_text("Note Amt"), shortest_ui_name = jbox.ui_text("NAmt")},
    ["/custom_properties/resonance"] = { internal_name = "Resonance", short_ui_name = jbox.ui_text("Reso"), shortest_ui_name = jbox.ui_text("Reso")},
    ["/custom_properties/compensation"] = { internal_name = "Compensation", short_ui_name = jbox.ui_text("Comp"), shortest_ui_name = jbox.ui_text("Comp")},
    ["/custom_properties/drive"] = { internal_name = "Drive", short_ui_name = jbox.ui_text("Drive"), shortest_ui_name = jbox.ui_text("Drv")},
    ["/custom_properties/output"] = { internal_name = "Output", short_ui_name = jbox.ui_text("Output"), shortest_ui_name = jbox.ui_text("Out")},
    ["/custom_properties/mix"] = { internal_name = "Mix", short_ui_name = jbox.ui_text("Mix"), shortest_ui_name = jbox.ui_text("Mix")},
}

ui_groups = {
}

audio_inputs = {
    audio_in_left_1 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Left 1")
    },
    audio_in_right_1 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Right 1")
    },
    audio_in_left_2 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Left 2")
    },
    audio_in_right_2 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Right 2")
    },
    audio_in_left_3 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Left 3")
    },
    audio_in_right_3 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Right 3")
    },
    audio_in_left_4 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Left 4")
    },
    audio_in_right_4 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Right 4")
    },
    audio_in_left_5 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Left 5")
    },
    audio_in_right_5 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Right 5")
    },
    audio_in_left_6 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Left 6")
    },
    audio_in_right_6 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Right 6")
    },
    audio_in_left_7 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Left 7")
    },
    audio_in_right_7 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Right 7")
    },
    audio_in_left_8 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Left 8")
    },
    audio_in_right_8 = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Right 8")
    },
    audio_in_frequency = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Frequency")
    },
    audio_in_resonance = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Resonance")
    },
}

audio_outputs = {
    audio_out_left_1 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Left 1")
    },
    audio_out_right_1 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Right 1")
    },
    audio_out_left_2 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Left 2")
    },
    audio_out_right_2 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Right 2")
    },
    audio_out_left_3 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Left 3")
    },
    audio_out_right_3 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Right 3")
    },
    audio_out_left_4 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Left 4")
    },
    audio_out_right_4 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Right 4")
    },
    audio_out_left_5 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Left 5")
    },
    audio_out_right_5 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Right 5")
    },
    audio_out_left_6 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Left 6")
    },
    audio_out_right_6 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Right 6")
    },
    audio_out_left_7 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Left 7")
    },
    audio_out_right_7 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Right 7")
    },
    audio_out_left_8 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Left 8")
    },
    audio_out_right_8 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Right 8")
    },
}

cv_inputs = {
    cv_in_envelope_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Envelope 1")
    },
    cv_in_envelope_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Envelope 2")
    },
    cv_in_envelope_3 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Envelope 3")
    },
    cv_in_envelope_4 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Envelope 4")
    },
    cv_in_envelope_5 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Envelope 5")
    },
    cv_in_envelope_6 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Envelope 6")
    },
    cv_in_envelope_7 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Envelope 7")
    },
    cv_in_envelope_8 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Envelope 8")
    },
    cv_in_frequency = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Frequency")
    },
    cv_in_resonance = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Resonance")
    },
    cv_in_note = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note")
    },
}

cv_outputs = {
    cv_out_note_thru = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note Thru")
    },
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_inputs/audio_in_left_1",
    right = "/audio_inputs/audio_in_left_2",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_inputs/audio_in_right_1",
    right = "/audio_inputs/audio_in_right_2",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_inputs/audio_in_left_3",
    right = "/audio_inputs/audio_in_left_4",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_inputs/audio_in_right_3",
    right = "/audio_inputs/audio_in_right_4",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_inputs/audio_in_left_5",
    right = "/audio_inputs/audio_in_left_6",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_inputs/audio_in_right_5",
    right = "/audio_inputs/audio_in_right_6",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_inputs/audio_in_left_7",
    right = "/audio_inputs/audio_in_left_8",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_inputs/audio_in_right_7",
    right = "/audio_inputs/audio_in_right_8",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_left_1",
    right = "/audio_outputs/audio_out_left_2",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_right_1",
    right = "/audio_outputs/audio_out_right_2",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_left_3",
    right = "/audio_outputs/audio_out_left_4",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_right_3",
    right = "/audio_outputs/audio_out_right_4",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_left_5",
    right = "/audio_outputs/audio_out_left_6",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_right_5",
    right = "/audio_outputs/audio_out_right_6",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_left_7",
    right = "/audio_outputs/audio_out_left_8",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_right_7",
    right = "/audio_outputs/audio_out_right_8",
}

jbox.add_stereo_effect_routing_hint{
    type = "true_stereo",
    left_input = "/audio_inputs/audio_in_left_1",
    right_input = "/audio_inputs/audio_in_left_2",
    left_output = "/audio_outputs/audio_out_left_1",
    right_output = "/audio_outputs/audio_out_left_2",
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_inputs/audio_in_left_1",
    right = "/audio_inputs/audio_in_left_2",
    auto_route_enable = true,
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_left_1",
    right = "/audio_outputs/audio_out_left_2",
    auto_route_enable = true,
}

jbox.set_effect_auto_bypass_routing {
    {"/audio_inputs/audio_in_left_1", "/audio_outputs/audio_out_left_1"},
    {"/audio_inputs/audio_in_right_1", "/audio_outputs/audio_out_right_1"},
    {"/audio_inputs/audio_in_left_2", "/audio_outputs/audio_out_left_2"},
    {"/audio_inputs/audio_in_right_2", "/audio_outputs/audio_out_right_2"},
    {"/audio_inputs/audio_in_left_3", "/audio_outputs/audio_out_left_3"},
    {"/audio_inputs/audio_in_right_3", "/audio_outputs/audio_out_right_3"},
    {"/audio_inputs/audio_in_left_4", "/audio_outputs/audio_out_left_4"},
    {"/audio_inputs/audio_in_right_4", "/audio_outputs/audio_out_right_4"},
    {"/audio_inputs/audio_in_left_5", "/audio_outputs/audio_out_left_5"},
    {"/audio_inputs/audio_in_right_5", "/audio_outputs/audio_out_right_5"},
    {"/audio_inputs/audio_in_left_6", "/audio_outputs/audio_out_left_6"},
    {"/audio_inputs/audio_in_right_6", "/audio_outputs/audio_out_right_6"},
    {"/audio_inputs/audio_in_left_7", "/audio_outputs/audio_out_left_7"},
    {"/audio_inputs/audio_in_right_7", "/audio_outputs/audio_out_right_7"},
    {"/audio_inputs/audio_in_left_8", "/audio_outputs/audio_out_left_8"},
    {"/audio_inputs/audio_in_right_8", "/audio_outputs/audio_out_right_8"},
}


