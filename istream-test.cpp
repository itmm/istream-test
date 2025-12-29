#include <iostream>

namespace tst {
	class istream: private std::streambuf, public std::istream {
			char ch_ { 'a'  - 1};

			int_type underflow() override {
				if (ch_ < 'c') {
					setg(&ch_, &ch_, &ch_ + 1);
					ch_++;
					return traits_type::to_int_type(ch_);
				}
				return traits_type::eof();
			}

		public:
			istream(): std::istream { this } {
				setg(&ch_, &ch_ + 1, &ch_ + 1);
			}

			void reset() {
				ch_ = 'a' - 1;
				clear();
			}
	};
};

int main() {
	tst::istream in;
	int ch;
	for (int i = 3; i > 0; --i) {
		while ((ch = in.get()) >= 0) {
			std::cout.put(ch);
		}
		std::cout.put('\n');
		in.reset();
	}
}
