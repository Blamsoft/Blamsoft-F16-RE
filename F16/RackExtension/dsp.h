#define BATCH_SIZE 64
#define PI 3.14159265358979323846

class pow_opt_t {
private:
	double x_prev;
	double y_prev;
	double r_prev;
public:
	inline double pow_opt(double x, double y) {
		if (x == x_prev && y == y_prev) {
			return r_prev;
		}
		else {
			x_prev = x;
			y_prev = y;
			r_prev = pow(x, y);
			return r_prev;
		}
	}
	pow_opt_t(void) : x_prev(0), y_prev(0), r_prev(0) {
	}
};

// ~jos/filters/Direct_Form_I.html
class tf1_t {
private:
	double prevInput, prevOutput;
public:
	tf1_t(void) : prevInput(0.0), prevOutput(0.0) {
	}
	inline double tick(double b0, double b1, double a1, double input) {
		double output;
		double summer = input*b0 + prevInput*b1;
		output = summer - a1*prevOutput;
		prevInput = input;
		prevOutput = output;
		return output;
	}
};

class pole_lp_t {
private:
	tf1_t *tf1;
public:
	pole_lp_t(void) {
		tf1 = new tf1_t();
	}
	inline double tick(double p, double input) {
		double b0 = 0.7692307692307692045 + 0.7692307692307692045*p;
		double b1 = 0.23076923076923075281 + 0.23076923076923075281*p;
		double a1 = p;
		return tf1->tick(b0, b1, a1, input);
	}
};

class vcf_t {
private:
	double g, freq_prev, k, res_prev;
	double y_a, y_b, y_c, y_d, y_d_prev;
	double tanh_y_a, tanh_y_b, tanh_y_c, tanh_y_d;
	double p, c, y;
	int quality_prev;
	int system_sample_rate_prev;
	pole_lp_t *pole_1;
	pole_lp_t *pole_2;
	pole_lp_t *pole_3;
	pole_lp_t *pole_4;
	class circular_buffer_t *in_samples;
	class circular_buffer_t *up_samples;
	class circular_buffer_t *filt_samples;
	class circular_buffer_t *out_samples;
	class oversample_t *oversampler;
	/*
	// offset calibration
	double frequency;
	double peak;
	double peak_prev;
	int counter;
	double offset;
	double sa;
	*/
	double tick_linear(int system_sample_rate, double freq, double res, double comp, double mix, int mode, int quality, double input);
	double tick_nonlinear(int system_sample_rate, double freq, double res, double comp, double mix, int mode, int quality, double input);
public:
	vcf_t(void);
	double tick(int system_sample_rate, double freq, double res, double comp, double mix, int mode, int quality, double input);
};

class dsp_t {
private:
	// data
	vcf_t *vcf_left_1;
	vcf_t *vcf_left_2;
	vcf_t *vcf_left_3;
	vcf_t *vcf_left_4;
	vcf_t *vcf_left_5;
	vcf_t *vcf_left_6;
	vcf_t *vcf_left_7;
	vcf_t *vcf_left_8;
	vcf_t *vcf_right_1;
	vcf_t *vcf_right_2;
	vcf_t *vcf_right_3;
	vcf_t *vcf_right_4;
	vcf_t *vcf_right_5;
	vcf_t *vcf_right_6;
	vcf_t *vcf_right_7;
	vcf_t *vcf_right_8;
	double frequency_1;
	double frequency_2;
	double frequency_3;
	double frequency_4;
	double frequency_5;
	double frequency_6;
	double frequency_7;
	double frequency_8;
	double seconds;
	// optimization variables
	double frequency_with_cv_value_prev;
	double master_tune_value_prev;
	double cutoff_note_prev;
	double cutoff_note_1_prev;
	double cutoff_note_2_prev;
	double cutoff_note_3_prev;
	double cutoff_note_4_prev;
	double cutoff_note_5_prev;
	double cutoff_note_6_prev;
	double cutoff_note_7_prev;
	double cutoff_note_8_prev;
	double frequency_1_prev;
	double frequency_2_prev;
	double frequency_3_prev;
	double frequency_4_prev;
	double frequency_5_prev;
	double frequency_6_prev;
	double frequency_7_prev;
	double frequency_8_prev;
	pow_opt_t *pow_input_gain;
	pow_opt_t *pow_output_gain;
	bool channel_left_1_active;
	bool channel_left_2_active;
	bool channel_left_3_active;
	bool channel_left_4_active;
	bool channel_left_5_active;
	bool channel_left_6_active;
	bool channel_left_7_active;
	bool channel_left_8_active;
	bool channel_right_1_active;
	bool channel_right_2_active;
	bool channel_right_3_active;
	bool channel_right_4_active;
	bool channel_right_5_active;
	bool channel_right_6_active;
	bool channel_right_7_active;
	bool channel_right_8_active;
	class circular_buffer_t *channel_left_1_bypass_samples;
	class circular_buffer_t *channel_left_2_bypass_samples;
	class circular_buffer_t *channel_left_3_bypass_samples;
	class circular_buffer_t *channel_left_4_bypass_samples;
	class circular_buffer_t *channel_left_5_bypass_samples;
	class circular_buffer_t *channel_left_6_bypass_samples;
	class circular_buffer_t *channel_left_7_bypass_samples;
	class circular_buffer_t *channel_left_8_bypass_samples;
	class circular_buffer_t *channel_right_1_bypass_samples;
	class circular_buffer_t *channel_right_2_bypass_samples;
	class circular_buffer_t *channel_right_3_bypass_samples;
	class circular_buffer_t *channel_right_4_bypass_samples;
	class circular_buffer_t *channel_right_5_bypass_samples;
	class circular_buffer_t *channel_right_6_bypass_samples;
	class circular_buffer_t *channel_right_7_bypass_samples;
	class circular_buffer_t *channel_right_8_bypass_samples;
	class PolyCV_receiver_t *polycv_receiver;
	int cv_in_note_value[8];
	// functions
	void calculate_cutoff(double modulation);
	// GUI Interface
	class data_t *const properties;
	class outputs_t *const outputs;
public:
	// Public Interface
	dsp_t(data_t *const properties_init, outputs_t *const outputs_init);
	void reset(void);
	void init(const dsp_t *const prev);
	void process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size);
	void note(int startIndex, int midiNum, int velocity);
	void transport(double play_position);
};