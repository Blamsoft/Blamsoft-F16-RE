-- F-16 GUI Script
-- Copyright 2013 Blamsoft, Inc.
format_version = "2.0"

front = jbox.panel{
	graphics= { main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/gui/Device_Name",
			},
		},
		-- Bypass
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Bypass/Fader/Fader_Bypass/Handle",
			},
			value="/custom_properties/builtin_onoffbypass",
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- ui_selector_text = "Bypass"
			-- crossfade = 10 ms
		},
		-- Magnitude Display
        jbox.static_decoration{
        	graphics={
				main_node="/root/gui/Magnitude_Display/Magnitude_Display/Display/Display/Glass",
			},
			blend_mode="normal"
	    },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Magnitude_Display/Magnitude_Display/Display/Display/Pixels",
			},
			display_width_pixels = 348,
			display_height_pixels = 96,
			draw_function="display_magnitude",
			gesture_function="recognize_gesture_magnitude",
			values={
				"/custom_properties/mode",
				"/custom_properties/display_mode",
				"/custom_properties/frequency",
				"/custom_properties/resonance",
				"/custom_properties/compensation",
				"/custom_properties/seconds",
			},
			-- ui_text = "Change Frequency and Resonance"
        },
		--jbox.number{
			-- value="/custom_properties/seconds",
			-- ui_name = "Seconds"
			-- rt_owner = true
		--},
		-- Mode Display
		jbox.static_decoration{
        	graphics={
				main_node="/root/gui/Controls/Mode_Display/Mode_Display/Display/Display/Glass",
			},
			blend_mode="normal"
	    },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Controls/Mode_Display/Mode_Display/Display/Display/Pixels",
			},
			display_width_pixels = 116,
			display_height_pixels = 16,
			draw_function="display_mode",
			gesture_function="recognize_gesture_mode",
			values={
				"/custom_properties/mode",
			},
			-- ui_text = "Change Mode"
        },
		--jbox.number{
			-- value = "/custom_properties/mode",
			-- ui_name = "Mode"
			-- short_ui_name = "Mode"
			-- shortest_ui_name = "Mode"
			-- ui_selector_text = "1 POLE LOW"
			-- ui_selector_text = "2 POLE LOW"
			-- ui_selector_text = "3 POLE LOW"
			-- ui_selector_text = "4 POLE LOW"
			-- ui_selector_text = "1 POLE HIGH"
			-- ui_selector_text = "2 POLE HIGH"
			-- ui_selector_text = "3 POLE HIGH"
			-- ui_selector_text = "4 POLE HIGH"
			-- ui_selector_text = "2 POLE BAND"
			-- ui_selector_text = "4 POLE BAND"
			-- ui_selector_text = "2 POLE NOTCH"
			-- ui_selector_text = "3 POLE PHASE"
			-- ui_selector_text = "2 HIGH + 1 LOW"
			-- ui_selector_text = "3 HIGH + 1 LOW"
			-- ui_selector_text = "2 NOTCH + 1 LOW"
			-- ui_selector_text = "3 PHASE + 1 LOW"
			-- crossfade = 10 ms
		--},
		-- Mode Up/Down
		jbox.step_button{
			graphics={
				main_node="/root/gui/Controls/Mode_Up_Down/Mode_Up_Down/Up_Down/Up",
				boundaries={left=-6.5, right=6.5, bottom=-2.7, top=4},
			},
			value = "/custom_properties/mode",
			increasing = false,
		},
		jbox.step_button{
			graphics={
				main_node="/root/gui/Controls/Mode_Up_Down/Mode_Up_Down/Up_Down/Down",
				boundaries={left=-6.5, right=6.5, bottom=-4, top=2.7},
			},
			value = "/custom_properties/mode",
		},
		-- Display Mode
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Display_Mode",
				boundaries={left=-8, right=8, bottom=-12, top=8},
				hit_boundaries={left=-8, right=8, bottom=-12, top=8},
			},
			value="/custom_properties/display_mode",
			-- ui_name = "Display Mode"
			-- ui_selector_text = "Decades"
			-- ui_selector_text = "Octaves"
			-- midi_cc = none
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Controls/Frequency",
				boundaries={left=-14, right=14, bottom=-17, top=14},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/frequency",
			-- ui_name = "Frequency"
			-- short_ui_name = "Freq"
			-- shortest_ui_name = "Freq"
			-- data_to_gui = 2*math.pow(10, 1 + 3*data_value)
			-- gui_to_data = (math.log10(gui_value/2) - 1)/3
			-- iir = 0.95
			-- default = 0.5
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Controls/Envelope_Amount",
				boundaries={left=-9, right=9, bottom=-13, top=10},
				hit_boundaries={left=-9, right=9, bottom=-9, top=9},
			},
			value = "/custom_properties/envelope_amount",
			-- ui_name = "Envelope Amount"
			-- short_ui_name = "Env Amt"
			-- shortest_ui_name = "EAmt"
			-- min = -5
			-- max = 5
			-- decimals = 1
			-- default = 0
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Controls/Note_Amount",
				boundaries={left=-10, right=10, bottom=-13, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/note_amount",
			-- ui_name = "Note Amount"
			-- short_ui_name = "Note Amt"
			-- shortest_ui_name = "NAmt"
			-- min = 0
			-- max = 1
			-- decimals = 1
			-- default = 0
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Controls/Resonance",
				boundaries={left=-10, right=10, bottom=-13, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/resonance",
			-- ui_name = "Resonance"
			-- short_ui_name = "Reso"
			-- shortest_ui_name = "Reso"
			-- min = 0
			-- max = 10
			-- decimals = 1
			-- iir = 0.95
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Controls/Compensation",
				boundaries={left=-10, right=10, bottom=-13, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/compensation",
			-- ui_name = "Compensation"
			-- short_ui_name = "Comp"
			-- shortest_ui_name = "Comp"
			-- min = 0
			-- max = 1
			-- decimals = 1
			-- iir = 0.99
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Controls/Drive",
				boundaries={left=-10, right=10, bottom=-13, top=10},
				hit_boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/drive",
			-- ui_name = "Drive"
			-- short_ui_name = "Drive"
			-- shortest_ui_name = "Drv"
			-- min = -24
			-- max = 24
			-- decimals = 1
			-- iir = 0.99
			-- units = "dB"
			-- default = 0
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Controls/Output",
				boundaries={left=-13, right=13, bottom=-17, top=13},
				hit_boundaries={left=-13, right=13, bottom=-13, top=13},
			},
			value = "/custom_properties/output",
			-- ui_name = "Output"
			-- short_ui_name = "Output"
			-- shortest_ui_name = "Out"
			-- min = -24
			-- max = 24
			-- decimals = 1
			-- iir = 0.99
			-- units = "dB"
			-- default = 0
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Controls/Mix",
				boundaries={left=-14, right=14, bottom=-17, top=14},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/mix",
			-- ui_name = "Mix"
			-- short_ui_name = "Mix"
			-- shortest_ui_name = "Mix"
			-- min = 0
			-- max = 100
			-- default = 100
			-- decimals = 1
			-- units = "%"
			-- iir = 0.99
		},
	},
}

back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Placeholder
		jbox.placeholder{
			graphics={
				main_node="/root/Placeholder",
			},
		},
		-- Switches
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Quality_Switch_Fader",
				boundaries={left=-8, right=8, bottom=-4, top=4},
			},
			value = "/custom_properties/quality",
			orientation = "horizontal",
			inset1 = 1.8,
			inset2 = 1.8 ,
			handle_size_mm = 5.2,
			-- ui_name = "Quality"
			-- default = 0
			-- ui_selector_text = "Normal"
			-- ui_selector_text = "High"
			-- midi_cc = none
			-- crossfade = 50 ms
		},
		-- Envelope Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Envelope/CV_Envelope_1",
			},
			socket = "/cv_inputs/cv_in_envelope_1",
			-- ui_name = "CV Input Envelope 1"
			-- iir = 0.95
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Envelope/CV_Envelope_2",
			},
			socket = "/cv_inputs/cv_in_envelope_2",
			-- ui_name = "CV Input Envelope 2"
			-- iir = 0.95
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Envelope/CV_Envelope_3",
			},
			socket = "/cv_inputs/cv_in_envelope_3",
			-- ui_name = "CV Input Envelope 3"
			-- iir = 0.95
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Envelope/CV_Envelope_4",
			},
			socket = "/cv_inputs/cv_in_envelope_4",
			-- ui_name = "CV Input Envelope 4"
			-- iir = 0.95
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Envelope/CV_Envelope_5",
			},
			socket = "/cv_inputs/cv_in_envelope_5",
			-- ui_name = "CV Input Envelope 5"
			-- iir = 0.95
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Envelope/CV_Envelope_6",
			},
			socket = "/cv_inputs/cv_in_envelope_6",
			-- ui_name = "CV Input Envelope 6"
			-- iir = 0.95
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Envelope/CV_Envelope_7",
			},
			socket = "/cv_inputs/cv_in_envelope_7",
			-- ui_name = "CV Input Envelope 7"
			-- iir = 0.95
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Envelope/CV_Envelope_8",
			},
			socket = "/cv_inputs/cv_in_envelope_8",
			-- ui_name = "CV Input Envelope 8"
			-- iir = 0.95
		},
		-- Audio Inputs
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Left/Audio_In_1",
			},
			socket = "/audio_inputs/audio_in_left_1",
			-- ui_name = "Audio Input Left 1"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Right/Audio_In_1",
			},
			socket = "/audio_inputs/audio_in_right_1",
			-- ui_name = "Audio Input Right 1"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Left/Audio_In_2",
			},
			socket = "/audio_inputs/audio_in_left_2",
			-- ui_name = "Audio Input Left 2"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Right/Audio_In_2",
			},
			socket = "/audio_inputs/audio_in_right_2",
			-- ui_name = "Audio Input Right 2"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Left/Audio_In_3",
			},
			socket = "/audio_inputs/audio_in_left_3",
			-- ui_name = "Audio Input Left 3"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Right/Audio_In_3",
			},
			socket = "/audio_inputs/audio_in_right_3",
			-- ui_name = "Audio Input Right 3"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Left/Audio_In_4",
			},
			socket = "/audio_inputs/audio_in_left_4",
			-- ui_name = "Audio Input Left 4"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Right/Audio_In_4",
			},
			socket = "/audio_inputs/audio_in_right_4",
			-- ui_name = "Audio Input Right 4"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Left/Audio_In_5",
			},
			socket = "/audio_inputs/audio_in_left_5",
			-- ui_name = "Audio Input Left 5"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Right/Audio_In_5",
			},
			socket = "/audio_inputs/audio_in_right_5",
			-- ui_name = "Audio Input Right 5"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Left/Audio_In_6",
			},
			socket = "/audio_inputs/audio_in_left_6",
			-- ui_name = "Audio Input Left 6"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Right/Audio_In_6",
			},
			socket = "/audio_inputs/audio_in_right_6",
			-- ui_name = "Audio Input Right 6"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Left/Audio_In_7",
			},
			socket = "/audio_inputs/audio_in_left_7",
			-- ui_name = "Audio Input Left 7"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Right/Audio_In_7",
			},
			socket = "/audio_inputs/audio_in_right_7",
			-- ui_name = "Audio Input Right 7"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Left/Audio_In_8",
			},
			socket = "/audio_inputs/audio_in_left_8",
			-- ui_name = "Audio Input Left 8"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input_Right/Audio_In_8",
			},
			socket = "/audio_inputs/audio_in_right_8",
			-- ui_name = "Audio Input Right 8"
		},
		-- Audio Outputs
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Left/Audio_Out_1",
			},
			socket = "/audio_outputs/audio_out_left_1",
			-- ui_name = "Audio Output Left 1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Right/Audio_Out_1",
			},
			socket = "/audio_outputs/audio_out_right_1",
			-- ui_name = "Audio Output Right 1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Left/Audio_Out_2",
			},
			socket = "/audio_outputs/audio_out_left_2",
			-- ui_name = "Audio Output Left 2"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Right/Audio_Out_2",
			},
			socket = "/audio_outputs/audio_out_right_2",
			-- ui_name = "Audio Output Right 2"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Left/Audio_Out_3",
			},
			socket = "/audio_outputs/audio_out_left_3",
			-- ui_name = "Audio Output Left 3"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Right/Audio_Out_3",
			},
			socket = "/audio_outputs/audio_out_right_3",
			-- ui_name = "Audio Output Right 3"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Left/Audio_Out_4",
			},
			socket = "/audio_outputs/audio_out_left_4",
			-- ui_name = "Audio Output Left 4"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Right/Audio_Out_4",
			},
			socket = "/audio_outputs/audio_out_right_4",
			-- ui_name = "Audio Output Right 4"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Left/Audio_Out_5",
			},
			socket = "/audio_outputs/audio_out_left_5",
			-- ui_name = "Audio Output Left 5"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Right/Audio_Out_5",
			},
			socket = "/audio_outputs/audio_out_right_5",
			-- ui_name = "Audio Output Right 5"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Left/Audio_Out_6",
			},
			socket = "/audio_outputs/audio_out_left_6",
			-- ui_name = "Audio Output Left 6"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Right/Audio_Out_6",
			},
			socket = "/audio_outputs/audio_out_right_6",
			-- ui_name = "Audio Output Right 6"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Left/Audio_Out_7",
			},
			socket = "/audio_outputs/audio_out_left_7",
			-- ui_name = "Audio Output Left 7"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Right/Audio_Out_7",
			},
			socket = "/audio_outputs/audio_out_right_7",
			-- ui_name = "Audio Output Right 7"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Left/Audio_Out_8",
			},
			socket = "/audio_outputs/audio_out_left_8",
			-- ui_name = "Audio Output Left 8"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output_Right/Audio_Out_8",
			},
			socket = "/audio_outputs/audio_out_right_8",
			-- ui_name = "Audio Output Right 8"
		},
		-- Control Inputs
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Sockets_Controls/Audio_Frequency",
			},
			socket = "/audio_inputs/audio_in_frequency",
			-- ui_name = "Audio Input Frequency"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Sockets_Controls/Audio_Frequency_Trim",
			},
			value = "/custom_properties/audio_in_frequency_trim",
			-- ui_name = "Frequency Trim"
			-- min = 0
			-- max = 127
			-- default = 127
			-- decimals = 0
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/Sockets_Controls/CV_Frequency",
			},
			socket = "/cv_inputs/cv_in_frequency",
			-- ui_name = "CV Input Frequency"
			-- value = "/custom_properties/frequency"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/Sockets_Controls/CV_Frequency_Trim",
			},
			socket = "/cv_inputs/cv_in_frequency",
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Sockets_Controls/Audio_Resonance",
			},
			socket = "/audio_inputs/audio_in_resonance",
			-- ui_name = "Audio Input Resonance"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Sockets_Controls/Audio_Resonance_Trim",
			},
			value = "/custom_properties/audio_in_resonance_trim",
			-- ui_name = "Resonance Trim"
			-- min = 0
			-- max = 127
			-- default = 127
			-- decimals = 0
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/Sockets_Controls/CV_Resonance",
			},
			socket = "/cv_inputs/cv_in_resonance",
			-- ui_name = "CV Input Resonance"
			-- value = "/custom_properties/resonance"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/Sockets_Controls/CV_Resonance_Trim",
			},
			socket = "/cv_inputs/cv_in_resonance",
		},
		-- Note Input
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/Sockets_Controls/CV_Note",
			},
			socket = "/cv_inputs/cv_in_note",
			-- ui_name = "CV Input Note"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/Sockets_Controls/CV_Note_Thru",
			},
			socket = "/cv_outputs/cv_out_note_thru",
			-- ui_name = "CV Output Note Thru"
		},
	}
}

folded_front = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Bypass
		jbox.sequence_fader{
			graphics={
				main_node="/root/Bypass/Fader/Fader_Bypass/Handle",
			},
			value="/custom_properties/builtin_onoffbypass",
		},
	}
}

folded_back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
	},
	cable_origin = { main_node="/root/Cable_Origin" }
}
