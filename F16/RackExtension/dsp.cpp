#include <math.h>
#include "Jukebox.h"
#include "debug.h"
#include "tanh.h"
#include "circular.h"
#include "outputs.h"
#include "properties.h"
#include "PolyCV.h"
#include "dsp.h"
#include "oversample.h"

//#define tanh(x) tanh_lookup(x)
#define fabs(x) ((x) > 0 ? (x) : -(x))

/*
inline double tanh_lookup(double x) {
	if (x < 0) {
		x = -x;
		double findex = x/TANH_STEP_SIZE;
		#if BLAM_DEBUG
		if (x > 10) {
			x = 10;
			WriteDebug("Large tanh input: %f\n", -x);
		}
		#endif
		int rounded = (int)(findex + 0.5);
		if (rounded > 0) {
			double delta = findex - rounded + 1.0;
			double val_0 = *(double*)(tanh_table+rounded-1);
			double val_1 = *(double*)(tanh_table+rounded);
			double val_2 = *(double*)(tanh_table+rounded+1);
			double delta_1 = delta - 1.0;
			double delta_2 = delta - 2.0;
			double val_r = 0.5*delta_1*delta_2*val_0 - delta*delta_2*val_1 + 0.5*delta*delta_1*val_2;
			return -val_r;
		}
		else {
			int floored = (int)findex;
			double frac = findex - floored; 
			double val_1 = *(double*)(tanh_table+floored);
			double val_2 = *(double*)(tanh_table+floored+1);
			return -((1 - frac)*val_1 + frac*val_2);
		}
	}
	else {
		double findex = x/TANH_STEP_SIZE;
		#if BLAM_DEBUG
		if (x > 10) {
			x = 10;
			WriteDebug("Large tanh input: %f\n", x);
		}
		#endif
		int rounded = (int)(findex + 0.5);
		if (rounded > 0) {
			double delta = findex - rounded + 1.0;
			double val_0 = *(double*)(tanh_table+rounded-1);
			double val_1 = *(double*)(tanh_table+rounded);
			double val_2 = *(double*)(tanh_table+rounded+1);
			double delta_1 = delta - 1.0;
			double delta_2 = delta - 2.0;
			double val_r = 0.5*delta_1*delta_2*val_0 - delta*delta_2*val_1 + 0.5*delta*delta_1*val_2;
			return val_r;
		}
		else {
			int floored = (int)findex;
			double frac = findex - floored; 
			double val_1 = *(double*)(tanh_table+floored);
			double val_2 = *(double*)(tanh_table+floored+1);
			return (1 - frac)*val_1 + frac*val_2;
		}
	}
}
*/

inline double tanh_lookup(double x) {
	if (x < 0) {
		x = -x;
		double findex = x/TANH_STEP_SIZE;
		int floored = (int)findex;
		double frac = findex - floored; 
		if (floored > TANH_TABLE_SIZE-2) {
			floored = TANH_TABLE_SIZE-2;
			frac = 1.0;
		}
		double val_1 = *(double*)(tanh_table+floored);
		double val_2 = *(double*)(tanh_table+floored+1);
		return -((1 - frac)*val_1 + frac*val_2);
	}
	else {
		double findex = x/TANH_STEP_SIZE;
		int floored = (int)findex;
		double frac = findex - floored; 
		if (floored > TANH_TABLE_SIZE-2) {
			floored = TANH_TABLE_SIZE-2;
			frac = 1.0;
		}
		double val_1 = *(double*)(tanh_table+floored);
		double val_2 = *(double*)(tanh_table+floored+1);
		return (1 - frac)*val_1 + frac*val_2;
	}
}

vcf_t::vcf_t(void) : g(0), freq_prev(0), k(0), res_prev(0), y_a(0), y_b(0), y_c(0), y_d(0), y_d_prev(0), tanh_y_a(0), tanh_y_b(0), tanh_y_c(0), tanh_y_d(0) {
	p = 0.0;
	c = 0.0;
	y = 0.0;
	pole_1 = new pole_lp_t();
	pole_2 = new pole_lp_t();
	pole_3 = new pole_lp_t();
	pole_4 = new pole_lp_t();
	in_samples = new circular_buffer_t();
	up_samples = new circular_buffer_t();
	filt_samples = new circular_buffer_t();
	out_samples = new circular_buffer_t();
	oversampler = new oversample_t();
	quality_prev = 0;
	system_sample_rate_prev = 0;
	/*
	// offset calibration
	frequency = 39;
	sa = 0.1;
	offset = 0.1;
	counter = 0;
	peak = 0.0;
	peak_prev = 0.0;
	*/
}

inline double vcf_t::tick_nonlinear(int system_sample_rate, double freq, double res, double comp, double mix, int mode, int quality, double input) {
	int oversample_factor = 2;
	if (system_sample_rate <= 48000) {
		oversample_factor = 4;
	}
	else if (system_sample_rate <= 96000) {
		oversample_factor = 2;
	
	}
	/*
	// offset calibration - comp 0, 1-pole low
	freq = frequency;
	counter++;
	if (frequency < 20000 && counter < 4*system_sample_rate) {
		peak = 0;
	}
	else if (frequency < 20000 && counter > 8*system_sample_rate) {
		counter = 0;
		if (abs(peak - peak_prev) < 1e-4) {
			if (peak < 0.2) {
				offset += sa;
			}
			else {
				offset -= sa;
				sa /= 10;
				offset += sa;
			}
			if (sa < 0.0000001) {
				WriteDebug("freq: %f, offset: %.8f, peak: %f\n", freq, offset, peak);
				frequency *= 2;
				offset = 0.1;
				sa = 0.1;
			}
		}
		peak_prev = peak;
	}
	*/
	// calculate k
	if (res != res_prev || quality != quality_prev || system_sample_rate != system_sample_rate_prev) {
		double offset = -9.864487965661589e-14*freq*freq*freq + -4.331215431275813e-09*freq*freq + 1.416056440273631e-04*freq + 1.597792238131866e-02;
		k = (4.0 + offset)*res/10;
		res_prev = res;
	}
	// calculate g
	if (freq != freq_prev || quality != quality_prev || system_sample_rate != system_sample_rate_prev) {
		//WriteDebug("freq: %.8f, mult: %.8f\n", freq, 1.0 - 0.1*temp);
		double freq_log = log10(freq);
		double mult = -1.299405059576711e-02*freq_log*freq_log*freq_log + 7.433131434957374e-02*freq_log*freq_log + -1.300683784291986e-01*freq_log + 1.091934356169087e+00;
		g = 1.0 - exp(-2.0*PI*mult*freq / (oversample_factor*system_sample_rate));
		freq_prev = freq;
	}
	quality_prev = quality;
	system_sample_rate_prev = system_sample_rate;
	// upsample
	in_samples->pushSample(input);
	oversampler->upsample(in_samples, up_samples, oversample_factor);
	// filter
	const double Vt = 0.8;
	double mix_up = pow(0.01*mix, 0.5);
	while (up_samples->offset() > 0) {
		double input_up = up_samples->popSample();
		double x = input_up - k*0.5*(y_d + y_d_prev);
		double tanh_x = tanh(x / (2 * Vt));
		y_a += 2 * Vt*g*(tanh_x - tanh_y_a);
		tanh_y_a = tanh(y_a / (2 * Vt));
		y_b += 2 * Vt*g*(tanh_y_a - tanh_y_b);
		tanh_y_b = tanh(y_b / (2 * Vt));
		y_c += 2 * Vt*g*(tanh_y_b - tanh_y_c);
		tanh_y_c = tanh(y_c / (2 * Vt));
		y_d_prev = y_d;
		y_d += 2 * Vt*g*(tanh_y_c - tanh_y_d);
		tanh_y_d = tanh(y_d / (2 * Vt));
		tanh_x *= (1 + comp*k);
		double lp1 = (1 + comp*k)*tanh_y_a;
		double lp2 = (1 + comp*k)*tanh_y_b;
		double lp3 = (1 + comp*k)*tanh_y_c;
		double lp4 = (1 + comp*k)*tanh_y_d;
		double output_up = 0.0;
		switch (mode) {
		case MODE_1_POLE_LOW:
			output_up = lp1;
			break;
		case MODE_2_POLE_LOW:
			output_up = lp2;
			break;
		case MODE_3_POLE_LOW:
			output_up = lp3;
			break;
		case MODE_4_POLE_LOW:
			output_up = lp4;
			break;
		case MODE_1_POLE_HIGH:
			output_up = tanh_x - lp1;
			break;
		case MODE_2_POLE_HIGH:
			output_up = tanh_x - 2 * lp1 + lp2;
			break;
		case MODE_3_POLE_HIGH:
			output_up = tanh_x - 3 * lp1 + 3 * lp2 - lp3;
			break;
		case MODE_4_POLE_HIGH:
			output_up = tanh_x - 4 * lp1 + 6 * lp2 - 4 * lp3 + lp4;
			break;
		case MODE_2_POLE_BAND:
			output_up = 2 * lp1 - 2 * lp2;
			break;
		case MODE_4_POLE_BAND:
			output_up = 4 * lp2 - 8 * lp3 + 4 * lp4;
			break;
		case MODE_2_POLE_NOTCH:
			output_up = tanh_x - 2 * lp1 + 2 * lp2;
			break;
		case MODE_3_POLE_PHASE:
			output_up = tanh_x - 3 * lp1 + 6 * lp2 - 4 * lp3;
			break;
		case MODE_2_HIGH_1_LOW:
			output_up = (lp1 - 2 * lp2 + lp3) / 0.384900179457943;
			break;
		case MODE_3_HIGH_1_LOW:
			output_up = (lp1 - 3 * lp2 + 3 * lp3 - lp4) / 0.3247595264189695;
			break;
		case MODE_2_NOTCH_1_LOW:
			output_up = lp1 - 2 * lp2 + 2 * lp3;
			break;
		case MODE_3_PHASE_1_LOW:
			output_up = (lp1 - 3 * lp2 + 6 * lp3 - 4 * lp4) / 0.880086296522053;
			break;
		default:
			output_up = 0.0;
		}
		output_up *= 2 * Vt;
		output_up = (1 - mix_up)*input_up + mix_up*output_up;
		filt_samples->pushSample(output_up);
	}
	// downsample
	oversampler->downsample(filt_samples, out_samples, oversample_factor);
	double output = out_samples->popSample();
	/*
	// offset calibration
	if (output > peak) {
		peak = output;
	}
	*/
	return output;
}

inline double vcf_t::tick_linear(int system_sample_rate, double freq, double res, double comp, double mix, int mode, int quality, double input) {
	int oversample_factor = 1;
	/*
	// offset calibration - comp 0, 1-pole low
	freq = frequency;
	counter++;
	if (frequency < 20000 && counter < 4*system_sample_rate) {
		peak = 0;
	}
	else if (frequency < 20000 && counter > 8*system_sample_rate) {
		counter = 0;
		if (abs(peak - peak_prev) < 1e-4) { 
			if (peak < 0.2) {
				offset += sa;
			}
			else {
				offset -= sa;
				sa /= 10;
				offset += sa;
			}
			if (sa < 0.0000001) {
				WriteDebug("freq: %f, offset: %.8f, peak: %f\n", freq, offset, peak);
				frequency *= 2;
				offset = 0.1;
				sa = 0.1;
			}
		}
		peak_prev = peak;
	}
	*/
	if (freq != freq_prev || quality != quality_prev || system_sample_rate != system_sample_rate_prev) {
		double omega = 2*PI*(freq/system_sample_rate);
		double pow_omega_5 = omega*omega*omega*omega*omega;
		double pow_omega_4 = omega*omega*omega*omega;
		double pow_omega_3 = omega*omega*omega;
		double pow_omega_2 = omega*omega;
		if (omega > PI/6) {
			p = 0.0046918*pow_omega_5 - 0.0431154*pow_omega_4 + 0.1666894*pow_omega_3 - 0.4407884*pow_omega_2 + 0.9931584*omega - 0.9935217;
			c = 3.6311e-04*pow_omega_5 - 1.3316e-02*pow_omega_4+ 7.1606e-02*pow_omega_3 - 1.6954e-01*pow_omega_2 + 8.7065e-02*omega + 9.9823e-01;
		}
		else {
			p = 0.093608*pow_omega_5 - 0.231335*pow_omega_4 + 0.355746*pow_omega_3 - 0.557338*pow_omega_2 + 1.035123*omega - 1.000064;
			c = -1.169892*pow_omega_5 + 1.666437*pow_omega_4 - 0.811486*pow_omega_3 + 0.037621*pow_omega_2 + 0.066306*omega + 0.998841;
		}
		freq_prev = freq;
	}
	if (res != res_prev || quality != quality_prev || system_sample_rate != system_sample_rate_prev) {
		double offset = 3.049154026736668e-14*freq*freq*freq + 4.125722954917359e-10*freq*freq + -1.659464209646726e-06*freq + 2.587807519019636e-02;
		k = (4.0 + offset)*res/10;
		res_prev = res;
	}
	quality_prev = quality;
	system_sample_rate_prev = system_sample_rate;
	// upsample
	in_samples->pushSample(input);
	oversampler->upsample(in_samples, up_samples, oversample_factor);
	double mix_up = pow(0.01*mix, 0.5);
	while (up_samples->offset() > 0) {
		double input_up = up_samples->popSample();
		double x = input_up;
		x -= c*k*y;
		x = 2.0*tanh(0.5*x);
		double lp1 = pole_1->tick(p, x);
		double lp2 = pole_2->tick(p, lp1);
		double lp3 = pole_3->tick(p, lp2);
		double lp4 = pole_4->tick(p, lp3);
		y = lp4;
		double output_up = 0.0;
		switch (mode) {
			case MODE_1_POLE_LOW:
				output_up = lp1;
				break;
			case MODE_2_POLE_LOW:
				output_up = lp2;
				break;
			case MODE_3_POLE_LOW:
				output_up = lp3;
				break;
			case MODE_4_POLE_LOW:
				output_up = lp4;
				break;
			case MODE_1_POLE_HIGH:
				output_up = x - lp1;
				break;
			case MODE_2_POLE_HIGH:
				output_up = x - 2*lp1 + lp2;
				break;
			case MODE_3_POLE_HIGH:
				output_up = x - 3*lp1 + 3*lp2 - lp3;
				break;
			case MODE_4_POLE_HIGH:
				output_up = x - 4*lp1 + 6*lp2 - 4*lp3 + lp4;
				break;
			case MODE_2_POLE_BAND:
				output_up = 2*lp1 - 2*lp2;
				break;
			case MODE_4_POLE_BAND:
				output_up = 4*lp2 - 8*lp3 + 4*lp4;
				break;
			case MODE_2_POLE_NOTCH:
				output_up = x - 2*lp1 + 2*lp2;
				break;
			case MODE_3_POLE_PHASE:
				output_up = x - 3*lp1 + 6*lp2 - 4*lp3;
				break;
			case MODE_2_HIGH_1_LOW:
				output_up = (lp1 - 2*lp2 + lp3)/0.384900179457943;
				break;
			case MODE_3_HIGH_1_LOW:
				output_up = (lp1 - 3*lp2 + 3*lp3 - lp4)/0.3247595264189695;
				break;
			case MODE_2_NOTCH_1_LOW:
				output_up = lp1 - 2*lp2 + 2*lp3;
				break;
			case MODE_3_PHASE_1_LOW:
				output_up = (lp1 - 3*lp2 + 6*lp3 - 4*lp4)/0.880086296522053;
				break;
			default:
				output_up = 0.0;
		}
		output_up *= (1 + comp*k);
		output_up = (1 - mix_up)*input_up + mix_up*output_up;
		filt_samples->pushSample(output_up);
	}
	// downsample
	oversampler->downsample(filt_samples, out_samples, oversample_factor);
	double output = out_samples->popSample();
	/*
	// offset calibration
	if (output > peak) {
		peak = output;
	}
	*/
	return output;
}

inline double vcf_t::tick(int system_sample_rate, double freq, double res, double comp, double mix, int mode, int quality, double input) {
	if (quality == QUALITY_NORMAL) {
		return tick_linear(system_sample_rate, freq, res, comp, mix, mode, quality, input);
	}
	else {
		return tick_nonlinear(system_sample_rate, freq, res, comp, mix, mode, quality, input);;
	}
}

void dsp_t::calculate_cutoff(double modulation) {
	double cutoff_note;
	if (properties->frequency_with_cv_value != frequency_with_cv_value_prev || properties->master_tune_value != master_tune_value_prev) {
		cutoff_note = 69.0 + 12.0*log(properties->frequency_with_cv_value/properties->master_tune_value)/log(2.0);
		cutoff_note_prev = cutoff_note;
		frequency_with_cv_value_prev = properties->frequency_with_cv_value;
		master_tune_value_prev = properties->master_tune_value;
	}
	else {
		cutoff_note = cutoff_note_prev;
	}
	double cutoff_note_1 = cutoff_note;
	double cutoff_note_2 = cutoff_note;
	double cutoff_note_3 = cutoff_note;
	double cutoff_note_4 = cutoff_note;
	double cutoff_note_5 = cutoff_note;
	double cutoff_note_6 = cutoff_note;
	double cutoff_note_7 = cutoff_note;
	double cutoff_note_8 = cutoff_note;
	cutoff_note_1 += properties->note_amount_filtered*(cv_in_note_value[0] - 64);
	cutoff_note_2 += properties->note_amount_filtered*(cv_in_note_value[1] - 64);
	cutoff_note_3 += properties->note_amount_filtered*(cv_in_note_value[2] - 64);
	cutoff_note_4 += properties->note_amount_filtered*(cv_in_note_value[3] - 64);
	cutoff_note_5 += properties->note_amount_filtered*(cv_in_note_value[4] - 64);
	cutoff_note_6 += properties->note_amount_filtered*(cv_in_note_value[5] - 64);
	cutoff_note_7 += properties->note_amount_filtered*(cv_in_note_value[6] - 64);
	cutoff_note_8 += properties->note_amount_filtered*(cv_in_note_value[7] - 64);
	if (properties->cv_in_envelope_1_connected) {
		cutoff_note_1 += properties->cv_in_envelope_1_filtered*12*(7.0/5.0)*properties->envelope_amount_value;
	}
	if (properties->cv_in_envelope_2_connected) {
		cutoff_note_2 += properties->cv_in_envelope_2_filtered*12*(7.0/5.0)*properties->envelope_amount_value;
	}
	if (properties->cv_in_envelope_3_connected) {
		cutoff_note_3 += properties->cv_in_envelope_3_filtered*12*(7.0/5.0)*properties->envelope_amount_value;
	}
	if (properties->cv_in_envelope_4_connected) {
		cutoff_note_4 += properties->cv_in_envelope_4_filtered*12*(7.0/5.0)*properties->envelope_amount_value;
	}
	if (properties->cv_in_envelope_5_connected) {
		cutoff_note_5 += properties->cv_in_envelope_5_filtered*12*(7.0/5.0)*properties->envelope_amount_value;
	}
	if (properties->cv_in_envelope_6_connected) {
		cutoff_note_6 += properties->cv_in_envelope_6_filtered*12*(7.0/5.0)*properties->envelope_amount_value;
	}
	if (properties->cv_in_envelope_7_connected) {
		cutoff_note_7 += properties->cv_in_envelope_7_filtered*12*(7.0/5.0)*properties->envelope_amount_value;
	}
	if (properties->cv_in_envelope_8_connected) {
		cutoff_note_8 += properties->cv_in_envelope_8_filtered*12*(7.0/5.0)*properties->envelope_amount_value;
	}
	if (((properties->audio_in_left_1_connected && properties->audio_out_left_1_connected) || (properties->audio_in_right_1_connected && properties->audio_out_right_1_connected)) && properties->onoffbypass == ONOFFBYPASS_ON) {
		// cutoff_note_1_prev
		if (cutoff_note_1 != cutoff_note_1_prev) {
			frequency_1 = properties->master_tune_value*pow(2, (0.992*cutoff_note_1-69.0)/12.0);
			frequency_1_prev = frequency_1;
			cutoff_note_1_prev = cutoff_note_1;
		}
		else {
			frequency_1 = frequency_1_prev;
		}
		if (properties->audio_in_frequency_connected) {
			if (modulation > 0) {
				frequency_1 += properties->audio_in_frequency_trim*4*frequency_1*modulation;
			}
			else {
				frequency_1 -= properties->audio_in_frequency_trim*0.25*frequency_1*modulation;
			}
		}
		if (frequency_1 > 20000) {
			frequency_1 = 20000;
		}
		else if (frequency_1 < 1) {
			frequency_1 = 1;
		}
	}
	if (((properties->audio_in_left_2_connected && properties->audio_out_left_2_connected) || (properties->audio_in_right_2_connected && properties->audio_out_right_2_connected)) && properties->onoffbypass == ONOFFBYPASS_ON) {
		if (cutoff_note_2 != cutoff_note_2_prev) {
			frequency_2 = properties->master_tune_value*pow(2, (0.992*cutoff_note_2-69.0)/12.0);
			frequency_2_prev = frequency_2;
			cutoff_note_2_prev = cutoff_note_2;
		}
		else {
			frequency_2 = frequency_2_prev;
		}
		if (properties->audio_in_frequency_connected) {
			if (modulation > 0) {
				frequency_2 += properties->audio_in_frequency_trim*4*frequency_2*modulation;
			}
			else {
				frequency_2 -= properties->audio_in_frequency_trim*0.25*frequency_2*modulation;
			}
		}
		if (frequency_2 > 20000) {
			frequency_2 = 20000;
		}
		else if (frequency_2 < 1) {
			frequency_2 = 1;
		}
	}
	if (((properties->audio_in_left_3_connected && properties->audio_out_left_3_connected) || (properties->audio_in_right_3_connected && properties->audio_out_right_3_connected)) && properties->onoffbypass == ONOFFBYPASS_ON) {
		if (cutoff_note_3 != cutoff_note_3_prev) {
			frequency_3 = properties->master_tune_value*pow(2, (0.992*cutoff_note_3-69.0)/12.0);
			frequency_3_prev = frequency_3;
			cutoff_note_3_prev = cutoff_note_3;
		}
		else {
			frequency_3 = frequency_3_prev;
		}
		if (properties->audio_in_frequency_connected) {
			if (modulation > 0) {
				frequency_3 += properties->audio_in_frequency_trim*4*frequency_3*modulation;
			}
			else {
				frequency_3 -= properties->audio_in_frequency_trim*0.25*frequency_3*modulation;
			}
		}
		if (frequency_3 > 20000) {
			frequency_3 = 20000;
		}
		else if (frequency_3 < 1) {
			frequency_3 = 1;
		}
	}
	if (((properties->audio_in_left_4_connected && properties->audio_out_left_4_connected) || (properties->audio_in_right_4_connected && properties->audio_out_right_4_connected)) && properties->onoffbypass == ONOFFBYPASS_ON) {
		if (cutoff_note_4 != cutoff_note_4_prev) {
			frequency_4 = properties->master_tune_value*pow(2, (0.992*cutoff_note_4-69.0)/12.0);
			frequency_4_prev = frequency_4;
			cutoff_note_4_prev = cutoff_note_4;
		}
		else {
			frequency_4 = frequency_4_prev;
		}
		if (properties->audio_in_frequency_connected) {
			if (modulation > 0) {
				frequency_4 += properties->audio_in_frequency_trim*4*frequency_4*modulation;
			}
			else {
				frequency_4 -= properties->audio_in_frequency_trim*0.25*frequency_4*modulation;
			}
		}
		if (frequency_4 > 20000) {
			frequency_4 = 20000;
		}
		else if (frequency_4 < 1) {
			frequency_4 = 1;
		}
	}
	if (((properties->audio_in_left_5_connected && properties->audio_out_left_5_connected) || (properties->audio_in_right_5_connected && properties->audio_out_right_5_connected)) && properties->onoffbypass == ONOFFBYPASS_ON) {
		if (cutoff_note_5 != cutoff_note_5_prev) {
			frequency_5 = properties->master_tune_value*pow(2, (0.992*cutoff_note_5-69.0)/12.0);
			frequency_5_prev = frequency_5;
			cutoff_note_5_prev = cutoff_note_5;
		}
		else {
			frequency_5 = frequency_5_prev;
		}
		if (properties->audio_in_frequency_connected) {
			if (modulation > 0) {
				frequency_5 += properties->audio_in_frequency_trim*4*frequency_5*modulation;
			}
			else {
				frequency_5 -= properties->audio_in_frequency_trim*0.25*frequency_5*modulation;
			}
		}
		if (frequency_5 > 20000) {
			frequency_5 = 20000;
		}
		else if (frequency_5 < 1) {
			frequency_5 = 1;
		}
	}
	if (((properties->audio_in_left_6_connected && properties->audio_out_left_6_connected) || (properties->audio_in_right_6_connected && properties->audio_out_right_6_connected)) && properties->onoffbypass == ONOFFBYPASS_ON) {
		if (cutoff_note_6 != cutoff_note_6_prev) {
			frequency_6 = properties->master_tune_value*pow(2, (0.992*cutoff_note_6-69.0)/12.0);
			frequency_6_prev = frequency_6;
			cutoff_note_6_prev = cutoff_note_6;
		}
		else {
			frequency_6 = frequency_6_prev;
		}
		if (properties->audio_in_frequency_connected) {
			if (modulation > 0) {
				frequency_6 += properties->audio_in_frequency_trim*4*frequency_6*modulation;
			}
			else {
				frequency_6 -= properties->audio_in_frequency_trim*0.25*frequency_6*modulation;
			}
		}
		if (frequency_6 > 20000) {
			frequency_6 = 20000;
		}
		else if (frequency_6 < 1) {
			frequency_6 = 1;
		}
	}
	if (((properties->audio_in_left_7_connected && properties->audio_out_left_7_connected) || (properties->audio_in_right_7_connected && properties->audio_out_right_7_connected)) && properties->onoffbypass == ONOFFBYPASS_ON) {
		if (cutoff_note_7 != cutoff_note_7_prev) {
			frequency_7 = properties->master_tune_value*pow(2, (0.992*cutoff_note_7-69.0)/12.0);
			frequency_7_prev = frequency_7;
			cutoff_note_7_prev = cutoff_note_7;
		}
		else {
			frequency_7 = frequency_7_prev;
		}
		if (properties->audio_in_frequency_connected) {
			if (modulation > 0) {
				frequency_7 += properties->audio_in_frequency_trim*4*frequency_7*modulation;
			}
			else {
				frequency_7 -= properties->audio_in_frequency_trim*0.25*frequency_7*modulation;
			}
		}
		if (frequency_7 > 20000) {
			frequency_7 = 20000;
		}
		else if (frequency_7 < 1) {
			frequency_7 = 1;
		}
	}
	if (((properties->audio_in_left_8_connected && properties->audio_out_left_8_connected) || (properties->audio_in_right_8_connected && properties->audio_out_right_8_connected)) && properties->onoffbypass == ONOFFBYPASS_ON) {
		if (cutoff_note_8 != cutoff_note_8_prev) {
			frequency_8 = properties->master_tune_value*pow(2, (0.992*cutoff_note_8-69.0)/12.0);
			frequency_8_prev = frequency_8;
			cutoff_note_8_prev = cutoff_note_8;
		}
		else {
			frequency_8 = frequency_8_prev;
		}
		if (properties->audio_in_frequency_connected) {
			if (modulation > 0) {
				frequency_8 += properties->audio_in_frequency_trim*4*frequency_8*modulation;
			}
			else {
				frequency_8 -= properties->audio_in_frequency_trim*0.25*frequency_8*modulation;
			}
		}
		if (frequency_8 > 20000) {
			frequency_8 = 20000;
		}
		else if (frequency_8 < 1) {
			frequency_8 = 1;
		}
	}
}

// --- Public ---
dsp_t::dsp_t(data_t *const properties_init, outputs_t *const outputs_init) : 
	properties(properties_init), outputs(outputs_init),
	frequency_1(0.0), frequency_2(0.0), frequency_3(0.0), frequency_4(0.0),
	frequency_5(0.0), frequency_6(0.0), frequency_7(0.0), frequency_8(0.0),
	frequency_1_prev(0.0), frequency_2_prev(0.0), frequency_3_prev(0.0), frequency_4_prev(0.0),
	frequency_5_prev(0.0), frequency_6_prev(0.0), frequency_7_prev(0.0), frequency_8_prev(0.0),
	cutoff_note_1_prev(0), cutoff_note_2_prev(0), cutoff_note_3_prev(0), cutoff_note_4_prev(0),
	cutoff_note_5_prev(0), cutoff_note_6_prev(0), cutoff_note_7_prev(0), cutoff_note_8_prev(0),
	cutoff_note_prev(0), frequency_with_cv_value_prev(0), master_tune_value_prev(0), seconds(0),
	channel_left_1_active(false), channel_left_2_active(false), channel_left_3_active(false), channel_left_4_active(false),
	channel_left_5_active(false), channel_left_6_active(false), channel_left_7_active(false), channel_left_8_active(false),
	channel_right_1_active(false), channel_right_2_active(false), channel_right_3_active(false), channel_right_4_active(false),
	channel_right_5_active(false), channel_right_6_active(false), channel_right_7_active(false), channel_right_8_active(false) {
	vcf_left_1 = new vcf_t();
	vcf_left_2 = new vcf_t();
	vcf_left_3 = new vcf_t();
	vcf_left_4 = new vcf_t();
	vcf_left_5 = new vcf_t();
	vcf_left_6 = new vcf_t();
	vcf_left_7 = new vcf_t();
	vcf_left_8 = new vcf_t();
	vcf_right_1 = new vcf_t();
	vcf_right_2 = new vcf_t();
	vcf_right_3 = new vcf_t();
	vcf_right_4 = new vcf_t();
	vcf_right_5 = new vcf_t();
	vcf_right_6 = new vcf_t();
	vcf_right_7 = new vcf_t();
	vcf_right_8 = new vcf_t();
	pow_input_gain = new pow_opt_t();
	pow_output_gain = new pow_opt_t();
	polycv_receiver = new PolyCV_receiver_t;
	for (int i = 0; i < 8; i++) {
		cv_in_note_value[i] = 61;
	}
	channel_left_1_bypass_samples = new circular_buffer_t();
	channel_left_2_bypass_samples = new circular_buffer_t();
	channel_left_3_bypass_samples = new circular_buffer_t();
	channel_left_4_bypass_samples = new circular_buffer_t();
	channel_left_5_bypass_samples = new circular_buffer_t();
	channel_left_6_bypass_samples = new circular_buffer_t();
	channel_left_7_bypass_samples = new circular_buffer_t();
	channel_left_8_bypass_samples = new circular_buffer_t();
	channel_right_1_bypass_samples = new circular_buffer_t();
	channel_right_2_bypass_samples = new circular_buffer_t();
	channel_right_3_bypass_samples = new circular_buffer_t();
	channel_right_4_bypass_samples = new circular_buffer_t();
	channel_right_5_bypass_samples = new circular_buffer_t();
	channel_right_6_bypass_samples = new circular_buffer_t();
	channel_right_7_bypass_samples = new circular_buffer_t();
	channel_right_8_bypass_samples = new circular_buffer_t();
}

void dsp_t::reset(void) {
}

void dsp_t::init(const dsp_t *const prev) {
	seconds = prev->seconds;
	for (int i = 0; i < 8; i++) {
		cv_in_note_value[i] = prev->cv_in_note_value[i];
	}
}

void dsp_t::note(int startIndex, int midiNum, int velocity) {
	if (startIndex) {
	}
	bool polynote_valid = false;
	if (properties->cv_in_note_connected && properties->cv_in_note_value < 0) {
		if (polycv_receiver->note_handshake((TJBox_Float32)properties->cv_in_note_value) == 1) {
			polynote_valid = true;
		}
	}
	if (!polynote_valid) {
		if (velocity > 0) {
			for (int i = 0; i < 8; i++) {
				cv_in_note_value[i]= midiNum;
			}
		}
	}
}

void dsp_t::transport(double play_position) {
	if (play_position != 0.0) {
	}
}	

void dsp_t::process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size) {
	bool polynote_valid = false;
	if (properties->cv_in_note_connected && properties->cv_in_note_value < 0) {
		if (polycv_receiver->note_handshake((TJBox_Float32)properties->cv_in_note_value) == 1) {
			polynote_valid = true;
		}
	}
	else {
		polycv_receiver->reset_note_handshake();
	}
	if (polynote_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_note_value((TJBox_Float32)properties->cv_in_note_value);
		while (polycv_receiver->pop_event(&my_event)) {
			WriteDebug("receive note event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			if (my_event.channel < 8) {
				cv_in_note_value[my_event.channel] = my_event.note;
			}
		}
	}
	if (properties->cv_in_note_connected && properties->cv_in_note_value >= 0) {
		for (int i = 0; i < 8; i++) {
			cv_in_note_value[i]= (int)(properties->cv_in_note_value*127.0 + 0.5);
		}
	}
	for (int i = 0; i < batch_size; i++) {
		// left
		if (properties->audio_in_left_1_connected && properties->audio_out_left_1_connected && (fabs(input_buffers[AUDIO_IN_LEFT_1][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_left_1_active = true;
		if (properties->audio_in_left_2_connected && properties->audio_out_left_2_connected && (fabs(input_buffers[AUDIO_IN_LEFT_2][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_left_2_active = true;
		if (properties->audio_in_left_3_connected && properties->audio_out_left_3_connected && (fabs(input_buffers[AUDIO_IN_LEFT_3][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_left_3_active = true;
		if (properties->audio_in_left_4_connected && properties->audio_out_left_4_connected && (fabs(input_buffers[AUDIO_IN_LEFT_4][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_left_4_active = true;
		if (properties->audio_in_left_5_connected && properties->audio_out_left_5_connected && (fabs(input_buffers[AUDIO_IN_LEFT_5][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_left_5_active = true;
		if (properties->audio_in_left_6_connected && properties->audio_out_left_6_connected && (fabs(input_buffers[AUDIO_IN_LEFT_6][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_left_6_active = true;
		if (properties->audio_in_left_7_connected && properties->audio_out_left_7_connected && (fabs(input_buffers[AUDIO_IN_LEFT_7][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_left_7_active = true;
		if (properties->audio_in_left_8_connected && properties->audio_out_left_8_connected && (fabs(input_buffers[AUDIO_IN_LEFT_8][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_left_8_active = true;
		// right
		if (properties->audio_in_right_1_connected && properties->audio_out_right_1_connected && (fabs(input_buffers[AUDIO_IN_RIGHT_1][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_right_1_active = true;
		if (properties->audio_in_right_2_connected && properties->audio_out_right_2_connected && (fabs(input_buffers[AUDIO_IN_RIGHT_2][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_right_2_active = true;
		if (properties->audio_in_right_3_connected && properties->audio_out_right_3_connected && (fabs(input_buffers[AUDIO_IN_RIGHT_3][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_right_3_active = true;
		if (properties->audio_in_right_4_connected && properties->audio_out_right_4_connected && (fabs(input_buffers[AUDIO_IN_RIGHT_4][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_right_4_active = true;
		if (properties->audio_in_right_5_connected && properties->audio_out_right_5_connected && (fabs(input_buffers[AUDIO_IN_RIGHT_5][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_right_5_active = true;
		if (properties->audio_in_right_6_connected && properties->audio_out_right_6_connected && (fabs(input_buffers[AUDIO_IN_RIGHT_6][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_right_6_active = true;
		if (properties->audio_in_right_7_connected && properties->audio_out_right_7_connected && (fabs(input_buffers[AUDIO_IN_RIGHT_7][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_right_7_active = true;
		if (properties->audio_in_right_8_connected && properties->audio_out_right_8_connected && (fabs(input_buffers[AUDIO_IN_RIGHT_8][i]) > kJBox_SilentThreshold || properties->resonance_with_cv_value > 9.5)) channel_right_8_active = true;
	}
	for (int i = 0; i < batch_size; i++) {
		properties->tick(4);
		if (channel_left_1_active || channel_left_2_active || channel_left_3_active || channel_left_4_active || channel_left_5_active || channel_left_6_active || channel_left_7_active || channel_left_8_active ||
		    channel_right_1_active || channel_right_2_active || channel_right_3_active || channel_right_4_active || channel_right_5_active || channel_right_6_active || channel_right_7_active || channel_right_8_active) {
			calculate_cutoff(input_buffers[AUDIO_IN_FREQUENCY][i]);
		}
		double input_gain = pow_input_gain->pow_opt(10, properties->drive_value/20);
		double output_gain = pow_output_gain->pow_opt(10, properties->output_value/20);
		double resonance = properties->resonance_with_cv_value;
		if (properties->audio_in_resonance_connected) {
			resonance += properties->audio_in_resonance_trim_value*0.5*input_buffers[AUDIO_IN_RESONANCE][i];
			if (resonance < 0) {
				resonance = 0;
			}
			else if (resonance > 10) {
				resonance = 10;
			}
		}
		// left
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_left_1_active) {	
			output_buffers[AUDIO_OUT_LEFT_1][i] = (TJBox_AudioSample)(output_gain*vcf_left_1->tick(properties->system_sample_rate, 
																						 frequency_1, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_LEFT_1][i]));
		}
		else if (properties->audio_in_left_1_connected && properties->audio_out_left_1_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS  && channel_left_1_active) {
			channel_left_1_bypass_samples->pushSample(input_buffers[AUDIO_IN_LEFT_1][i]);
			output_buffers[AUDIO_OUT_LEFT_1][i] = (TJBox_Float32)channel_left_1_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_left_1_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_LEFT_1][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_left_2_active) {	
			output_buffers[AUDIO_OUT_LEFT_2][i] = (TJBox_AudioSample)(output_gain*vcf_left_2->tick(properties->system_sample_rate, 
																						 frequency_2, 
																						 resonance, 
																						 properties->compensation_value,
																					     properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_LEFT_2][i]));
		}
		else if (properties->audio_in_left_2_connected && properties->audio_out_left_2_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_left_2_active) {
			channel_left_2_bypass_samples->pushSample(input_buffers[AUDIO_IN_LEFT_2][i]);
			output_buffers[AUDIO_OUT_LEFT_2][i] = (TJBox_Float32)channel_left_2_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_left_2_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_LEFT_2][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_left_3_active) {	
			output_buffers[AUDIO_OUT_LEFT_3][i] = (TJBox_AudioSample)(output_gain*vcf_left_3->tick(properties->system_sample_rate, 
																						 frequency_3, 
																						 resonance, 
																						 properties->compensation_value,
																					     properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_LEFT_3][i]));
		}
		else if (properties->audio_in_left_3_connected && properties->audio_out_left_3_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_left_3_active) {
			channel_left_3_bypass_samples->pushSample(input_buffers[AUDIO_IN_LEFT_3][i]);
			output_buffers[AUDIO_OUT_LEFT_3][i] = (TJBox_Float32)channel_left_3_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_left_3_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_LEFT_3][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_left_4_active) {	
			output_buffers[AUDIO_OUT_LEFT_4][i] = (TJBox_AudioSample)(output_gain*vcf_left_4->tick(properties->system_sample_rate, 
																						 frequency_4, 
																						 resonance, 
																						 properties->compensation_value,
																					     properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_LEFT_4][i]));
		}
		else if (properties->audio_in_left_4_connected && properties->audio_out_left_4_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_left_4_active) {
			channel_left_4_bypass_samples->pushSample(input_buffers[AUDIO_IN_LEFT_4][i]);
			output_buffers[AUDIO_OUT_LEFT_4][i] = (TJBox_Float32)channel_left_4_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_left_4_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_LEFT_4][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_left_5_active) {	
			output_buffers[AUDIO_OUT_LEFT_5][i] = (TJBox_AudioSample)(output_gain*vcf_left_5->tick(properties->system_sample_rate, 
																						 frequency_5, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_LEFT_5][i]));
		}
		else if (properties->audio_in_left_5_connected && properties->audio_out_left_5_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_left_5_active) {
			channel_left_5_bypass_samples->pushSample(input_buffers[AUDIO_IN_LEFT_5][i]);
			output_buffers[AUDIO_OUT_LEFT_5][i] = (TJBox_Float32)channel_left_5_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_left_5_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_LEFT_5][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_left_6_active) {	
			output_buffers[AUDIO_OUT_LEFT_6][i] = (TJBox_AudioSample)(output_gain*vcf_left_6->tick(properties->system_sample_rate, 
																						 frequency_6, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_LEFT_6][i]));
		}
		else if (properties->audio_in_left_6_connected && properties->audio_out_left_6_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_left_6_active) {
			channel_left_6_bypass_samples->pushSample(input_buffers[AUDIO_IN_LEFT_6][i]);
			output_buffers[AUDIO_OUT_LEFT_6][i] = (TJBox_Float32)channel_left_6_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_left_6_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_LEFT_6][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_left_7_active) {	
			output_buffers[AUDIO_OUT_LEFT_7][i] = (TJBox_AudioSample)(output_gain*vcf_left_7->tick(properties->system_sample_rate, 
																						 frequency_7, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_LEFT_7][i]));
		}
		else if (properties->audio_in_left_7_connected && properties->audio_out_left_7_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_left_7_active) {
			channel_left_7_bypass_samples->pushSample(input_buffers[AUDIO_IN_LEFT_7][i]);
			output_buffers[AUDIO_OUT_LEFT_7][i] = (TJBox_Float32)channel_left_7_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_left_7_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_LEFT_7][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_left_8_active) {	
			output_buffers[AUDIO_OUT_LEFT_8][i] = (TJBox_AudioSample)(output_gain*vcf_left_8->tick(properties->system_sample_rate, 
																						 frequency_8, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_LEFT_8][i]));
		}
		else if (properties->audio_in_left_8_connected && properties->audio_out_left_8_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_left_8_active) {
			channel_left_8_bypass_samples->pushSample(input_buffers[AUDIO_IN_LEFT_8][i]);
			output_buffers[AUDIO_OUT_LEFT_8][i] = (TJBox_Float32)channel_left_8_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_left_8_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_LEFT_8][i] = 0.0;
		}
		// right
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_right_1_active) {	
			output_buffers[AUDIO_OUT_RIGHT_1][i] = (TJBox_AudioSample)(output_gain*vcf_right_1->tick(properties->system_sample_rate, 
																						 frequency_1, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_RIGHT_1][i]));
		}
		else if (properties->audio_in_right_1_connected && properties->audio_out_right_1_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS  && channel_right_1_active) {
			channel_right_1_bypass_samples->pushSample(input_buffers[AUDIO_IN_RIGHT_1][i]);
			output_buffers[AUDIO_OUT_RIGHT_1][i] = (TJBox_Float32)channel_right_1_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_right_1_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_RIGHT_1][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_right_2_active) {	
			output_buffers[AUDIO_OUT_RIGHT_2][i] = (TJBox_AudioSample)(output_gain*vcf_right_2->tick(properties->system_sample_rate, 
																						 frequency_2, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_RIGHT_2][i]));
		}
		else if (properties->audio_in_right_2_connected && properties->audio_out_right_2_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_right_2_active) {
			channel_right_2_bypass_samples->pushSample(input_buffers[AUDIO_IN_RIGHT_2][i]);
			output_buffers[AUDIO_OUT_RIGHT_2][i] = (TJBox_Float32)channel_right_2_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_right_2_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_RIGHT_2][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_right_3_active) {	
			output_buffers[AUDIO_OUT_RIGHT_3][i] = (TJBox_AudioSample)(output_gain*vcf_right_3->tick(properties->system_sample_rate, 
																						 frequency_3, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_RIGHT_3][i]));
		}
		else if (properties->audio_in_right_3_connected && properties->audio_out_right_3_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_right_3_active) {
			channel_right_3_bypass_samples->pushSample(input_buffers[AUDIO_IN_RIGHT_3][i]);
			output_buffers[AUDIO_OUT_RIGHT_3][i] = (TJBox_Float32)channel_right_3_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_right_3_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_RIGHT_3][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_right_4_active) {	
			output_buffers[AUDIO_OUT_RIGHT_4][i] = (TJBox_AudioSample)(output_gain*vcf_right_4->tick(properties->system_sample_rate, 
																						 frequency_4, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_RIGHT_4][i]));
		}
		else if (properties->audio_in_right_4_connected && properties->audio_out_right_4_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_right_4_active) {
			channel_right_4_bypass_samples->pushSample(input_buffers[AUDIO_IN_RIGHT_4][i]);
			output_buffers[AUDIO_OUT_RIGHT_4][i] = (TJBox_Float32)channel_right_4_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_right_4_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_RIGHT_4][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_right_5_active) {	
			output_buffers[AUDIO_OUT_RIGHT_5][i] = (TJBox_AudioSample)(output_gain*vcf_right_5->tick(properties->system_sample_rate, 
																						 frequency_5, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_RIGHT_5][i]));
		}
		else if (properties->audio_in_right_5_connected && properties->audio_out_right_5_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_right_5_active) {
			channel_right_5_bypass_samples->pushSample(input_buffers[AUDIO_IN_RIGHT_5][i]);
			output_buffers[AUDIO_OUT_RIGHT_5][i] = (TJBox_Float32)channel_right_5_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_right_5_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_RIGHT_5][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_right_6_active) {	
			output_buffers[AUDIO_OUT_RIGHT_6][i] = (TJBox_AudioSample)(output_gain*vcf_right_6->tick(properties->system_sample_rate, 
																						 frequency_6, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_RIGHT_6][i]));
		}
		else if (properties->audio_in_right_6_connected && properties->audio_out_right_6_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_right_6_active) {
			channel_right_6_bypass_samples->pushSample(input_buffers[AUDIO_IN_RIGHT_6][i]);
			output_buffers[AUDIO_OUT_RIGHT_6][i] = (TJBox_Float32)channel_right_6_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_right_6_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_RIGHT_6][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_right_7_active) {	
			output_buffers[AUDIO_OUT_RIGHT_7][i] = (TJBox_AudioSample)(output_gain*vcf_right_7->tick(properties->system_sample_rate, 
																						 frequency_7, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_RIGHT_7][i]));
		}
		else if (properties->audio_in_right_7_connected && properties->audio_out_right_7_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_right_7_active) {
			channel_right_7_bypass_samples->pushSample(input_buffers[AUDIO_IN_RIGHT_7][i]);
			output_buffers[AUDIO_OUT_RIGHT_7][i] = (TJBox_Float32)channel_right_7_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_right_7_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_RIGHT_7][i] = 0.0;
		}
		if (properties->onoffbypass == ONOFFBYPASS_ON && channel_right_8_active) {	
			output_buffers[AUDIO_OUT_RIGHT_8][i] = (TJBox_AudioSample)(output_gain*vcf_right_8->tick(properties->system_sample_rate, 
																						 frequency_8, 
																						 resonance, 
																						 properties->compensation_value,
																						 properties->mix_value,
																						 properties->mode, 
																						 properties->quality,
																						 input_gain*input_buffers[AUDIO_IN_RIGHT_8][i]));
		}
		else if (properties->audio_in_right_8_connected && properties->audio_out_right_8_connected && properties->onoffbypass == ONOFFBYPASS_BYPASS && channel_right_8_active) {
			channel_right_8_bypass_samples->pushSample(input_buffers[AUDIO_IN_RIGHT_8][i]);
			output_buffers[AUDIO_OUT_RIGHT_8][i] = (TJBox_Float32)channel_right_8_bypass_samples->readSample(-NUM_SYNC_POINTS);
			channel_right_8_bypass_samples->popSample();
		}
		else {
			output_buffers[AUDIO_OUT_RIGHT_8][i] = 0.0;
		}
		// mono to stereo left
		if (!properties->audio_in_left_1_connected && properties->audio_in_right_1_connected && properties->audio_out_left_1_connected) {
			output_buffers[AUDIO_OUT_LEFT_1][i] = output_buffers[AUDIO_OUT_RIGHT_1][i];
		}
		if (!properties->audio_in_left_2_connected && properties->audio_in_right_2_connected && properties->audio_out_left_2_connected) {
			output_buffers[AUDIO_OUT_LEFT_2][i] = output_buffers[AUDIO_OUT_RIGHT_2][i];
		}
		if (!properties->audio_in_left_3_connected && properties->audio_in_right_3_connected && properties->audio_out_left_3_connected) {
			output_buffers[AUDIO_OUT_LEFT_3][i] = output_buffers[AUDIO_OUT_RIGHT_3][i];
		}
		if (!properties->audio_in_left_4_connected && properties->audio_in_right_4_connected && properties->audio_out_left_4_connected) {
			output_buffers[AUDIO_OUT_LEFT_4][i] = output_buffers[AUDIO_OUT_RIGHT_4][i];
		}
		if (!properties->audio_in_left_5_connected && properties->audio_in_right_5_connected && properties->audio_out_left_5_connected) {
			output_buffers[AUDIO_OUT_LEFT_5][i] = output_buffers[AUDIO_OUT_RIGHT_5][i];
		}
		if (!properties->audio_in_left_6_connected && properties->audio_in_right_6_connected && properties->audio_out_left_6_connected) {
			output_buffers[AUDIO_OUT_LEFT_6][i] = output_buffers[AUDIO_OUT_RIGHT_6][i];
		}
		if (!properties->audio_in_left_7_connected && properties->audio_in_right_7_connected && properties->audio_out_left_7_connected) {
			output_buffers[AUDIO_OUT_LEFT_7][i] = output_buffers[AUDIO_OUT_RIGHT_7][i];
		}
		if (!properties->audio_in_left_8_connected && properties->audio_in_right_8_connected && properties->audio_out_left_8_connected) {
			output_buffers[AUDIO_OUT_LEFT_8][i] = output_buffers[AUDIO_OUT_RIGHT_8][i];
		}
		// mono to stereo right
		if (!properties->audio_in_right_1_connected && properties->audio_in_left_1_connected && properties->audio_out_right_1_connected) {
			output_buffers[AUDIO_OUT_RIGHT_1][i] = output_buffers[AUDIO_OUT_LEFT_1][i];
		}
		if (!properties->audio_in_right_2_connected && properties->audio_in_left_2_connected && properties->audio_out_right_2_connected) {
			output_buffers[AUDIO_OUT_RIGHT_2][i] = output_buffers[AUDIO_OUT_LEFT_2][i];
		}
		if (!properties->audio_in_right_3_connected && properties->audio_in_left_3_connected && properties->audio_out_right_3_connected) {
			output_buffers[AUDIO_OUT_RIGHT_3][i] = output_buffers[AUDIO_OUT_LEFT_3][i];
		}
		if (!properties->audio_in_right_4_connected && properties->audio_in_left_4_connected && properties->audio_out_right_4_connected) {
			output_buffers[AUDIO_OUT_RIGHT_4][i] = output_buffers[AUDIO_OUT_LEFT_4][i];
		}
		if (!properties->audio_in_right_5_connected && properties->audio_in_left_5_connected && properties->audio_out_right_5_connected) {
			output_buffers[AUDIO_OUT_RIGHT_5][i] = output_buffers[AUDIO_OUT_LEFT_5][i];
		}
		if (!properties->audio_in_right_6_connected && properties->audio_in_left_6_connected && properties->audio_out_right_6_connected) {
			output_buffers[AUDIO_OUT_RIGHT_6][i] = output_buffers[AUDIO_OUT_LEFT_6][i];
		}
		if (!properties->audio_in_right_7_connected && properties->audio_in_left_7_connected && properties->audio_out_right_7_connected) {
			output_buffers[AUDIO_OUT_RIGHT_7][i] = output_buffers[AUDIO_OUT_LEFT_7][i];
		}
		if (!properties->audio_in_right_8_connected && properties->audio_in_left_8_connected && properties->audio_out_right_8_connected) {
			output_buffers[AUDIO_OUT_RIGHT_8][i] = output_buffers[AUDIO_OUT_LEFT_8][i];
		}
	}
	// left
	channel_left_1_active = false;
	channel_left_2_active = false;
	channel_left_3_active = false;
	channel_left_4_active = false;
	channel_left_5_active = false;
	channel_left_6_active = false;
	channel_left_7_active = false;
	channel_left_8_active = false;
	// right
	channel_right_1_active = false;
	channel_right_2_active = false;
	channel_right_3_active = false;
	channel_right_4_active = false;
	channel_right_5_active = false;
	channel_right_6_active = false;
	channel_right_7_active = false;
	channel_right_8_active = false;
	for (int i = 0; i < batch_size; i++) {
		// left
		if (properties->audio_in_left_1_connected && properties->audio_out_left_1_connected && fabs(output_buffers[AUDIO_OUT_LEFT_1][i]) > kJBox_SilentThreshold) channel_left_1_active = true;
		if (properties->audio_in_left_2_connected && properties->audio_out_left_2_connected && fabs(output_buffers[AUDIO_OUT_LEFT_2][i]) > kJBox_SilentThreshold) channel_left_2_active = true;
		if (properties->audio_in_left_3_connected && properties->audio_out_left_3_connected && fabs(output_buffers[AUDIO_OUT_LEFT_3][i]) > kJBox_SilentThreshold) channel_left_3_active = true;
		if (properties->audio_in_left_4_connected && properties->audio_out_left_4_connected && fabs(output_buffers[AUDIO_OUT_LEFT_4][i]) > kJBox_SilentThreshold) channel_left_4_active = true;
		if (properties->audio_in_left_5_connected && properties->audio_out_left_5_connected && fabs(output_buffers[AUDIO_OUT_LEFT_5][i]) > kJBox_SilentThreshold) channel_left_5_active = true;
		if (properties->audio_in_left_6_connected && properties->audio_out_left_6_connected && fabs(output_buffers[AUDIO_OUT_LEFT_6][i]) > kJBox_SilentThreshold) channel_left_6_active = true;
		if (properties->audio_in_left_7_connected && properties->audio_out_left_7_connected && fabs(output_buffers[AUDIO_OUT_LEFT_7][i]) > kJBox_SilentThreshold) channel_left_7_active = true;
		if (properties->audio_in_left_8_connected && properties->audio_out_left_8_connected && fabs(output_buffers[AUDIO_OUT_LEFT_8][i]) > kJBox_SilentThreshold) channel_left_8_active = true;
		// right
		if (properties->audio_in_right_1_connected && properties->audio_out_right_1_connected && fabs(output_buffers[AUDIO_OUT_RIGHT_1][i]) > kJBox_SilentThreshold) channel_right_1_active = true;
		if (properties->audio_in_right_2_connected && properties->audio_out_right_2_connected && fabs(output_buffers[AUDIO_OUT_RIGHT_2][i]) > kJBox_SilentThreshold) channel_right_2_active = true;
		if (properties->audio_in_right_3_connected && properties->audio_out_right_3_connected && fabs(output_buffers[AUDIO_OUT_RIGHT_3][i]) > kJBox_SilentThreshold) channel_right_3_active = true;
		if (properties->audio_in_right_4_connected && properties->audio_out_right_4_connected && fabs(output_buffers[AUDIO_OUT_RIGHT_4][i]) > kJBox_SilentThreshold) channel_right_4_active = true;
		if (properties->audio_in_right_5_connected && properties->audio_out_right_5_connected && fabs(output_buffers[AUDIO_OUT_RIGHT_5][i]) > kJBox_SilentThreshold) channel_right_5_active = true;
		if (properties->audio_in_right_6_connected && properties->audio_out_right_6_connected && fabs(output_buffers[AUDIO_OUT_RIGHT_6][i]) > kJBox_SilentThreshold) channel_right_6_active = true;
		if (properties->audio_in_right_7_connected && properties->audio_out_right_7_connected && fabs(output_buffers[AUDIO_OUT_RIGHT_7][i]) > kJBox_SilentThreshold) channel_right_7_active = true;
		if (properties->audio_in_right_8_connected && properties->audio_out_right_8_connected && fabs(output_buffers[AUDIO_OUT_RIGHT_8][i]) > kJBox_SilentThreshold) channel_right_8_active = true;
	}
	if (seconds < 6) {
		outputs->seconds = floor(seconds*10)/1048576;
		seconds += 64.0/properties->system_sample_rate;
	}
	if (properties->cv_out_note_thru_connected) {
		outputs->cv_out_note_thru = properties->cv_in_note_value;
	}
	else {
		outputs->cv_out_note_thru = 0;
	}
}
