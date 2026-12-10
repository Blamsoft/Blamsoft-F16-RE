-- F-16 Analog Filter Controller
-- Copyright 2015 Blamsoft, Inc.
format_version = "1.0"

sample_rate_setup = {
	native = {
		22050,
		44100,
		48000,
		88200,
		96000,
		192000
	}
}

rt_input_setup = {
	notify = {
		"/environment/*",
		"/note_states/*",
		"/transport/play_pos",
		"/transport/tempo",
		"/transport/request_reset_audio",
		"/custom_properties/*",
        "/audio_inputs/audio_in_left_1/*",
        "/audio_inputs/audio_in_right_1/*",
        "/audio_inputs/audio_in_left_2/*",
        "/audio_inputs/audio_in_right_2/*",
        "/audio_inputs/audio_in_left_3/*",
        "/audio_inputs/audio_in_right_3/*",
        "/audio_inputs/audio_in_left_4/*",
        "/audio_inputs/audio_in_right_4/*",
        "/audio_inputs/audio_in_left_5/*",
        "/audio_inputs/audio_in_right_5/*",
        "/audio_inputs/audio_in_left_6/*",
        "/audio_inputs/audio_in_right_6/*",
        "/audio_inputs/audio_in_left_7/*",
        "/audio_inputs/audio_in_right_7/*",
        "/audio_inputs/audio_in_left_8/*",
        "/audio_inputs/audio_in_right_8/*",
        "/audio_inputs/audio_in_frequency/*",
        "/audio_inputs/audio_in_resonance/*",
        "/audio_outputs/audio_out_left_1/*",
        "/audio_outputs/audio_out_right_1/*",
        "/audio_outputs/audio_out_left_2/*",
        "/audio_outputs/audio_out_right_2/*",
        "/audio_outputs/audio_out_left_3/*",
        "/audio_outputs/audio_out_right_3/*",
        "/audio_outputs/audio_out_left_4/*",
        "/audio_outputs/audio_out_right_4/*",
        "/audio_outputs/audio_out_left_5/*",
        "/audio_outputs/audio_out_right_5/*",
        "/audio_outputs/audio_out_left_6/*",
        "/audio_outputs/audio_out_right_6/*",
        "/audio_outputs/audio_out_left_7/*",
        "/audio_outputs/audio_out_right_7/*",
        "/audio_outputs/audio_out_left_8/*",
        "/audio_outputs/audio_out_right_8/*",
        "/cv_inputs/cv_in_envelope_1/*",
        "/cv_inputs/cv_in_envelope_2/*",
        "/cv_inputs/cv_in_envelope_3/*",
        "/cv_inputs/cv_in_envelope_4/*",
        "/cv_inputs/cv_in_envelope_5/*",
        "/cv_inputs/cv_in_envelope_6/*",
        "/cv_inputs/cv_in_envelope_7/*",
        "/cv_inputs/cv_in_envelope_8/*",
        "/cv_inputs/cv_in_frequency/*",
        "/cv_inputs/cv_in_resonance/*",
        "/cv_inputs/cv_in_note/*",
        "/cv_outputs/cv_out_note_thru/*",
	}
}

-- user_code
rtc_bindings = {
	{ source = "/custom_properties/quality", dest = "/global_rtc/audio_out_latency" },
}

global_rtc = {
	audio_out_latency = function (source_property_path, new_value)
        jbox.store_property("/audio_outputs/audio_out_left_1/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_right_1/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_left_2/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_right_2/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_left_3/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_right_3/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_left_4/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_right_4/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_left_5/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_right_5/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_left_6/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_right_6/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_left_7/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_right_7/dsp_latency", 16);
        jbox.store_property("/audio_outputs/audio_out_left_8/dsp_latency", 16);
		jbox.store_property("/audio_outputs/audio_out_right_8/dsp_latency", 16);
	end,
}

