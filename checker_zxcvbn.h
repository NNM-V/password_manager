#ifndef PASSWORDCHECKER_CHECKERZXCVBN_H_
#define PASSWORDCHECKER_CHECKERZXCVBN_H_

#include "submodules/zxcvbn-c/zxcvbn.h"

#include <string>

class Checker_Zxcvbn {
    private:
        ZxcMatch_t *info_;
        std::string password_;
        double entropy_;
        const char* c_;
    public:
        Checker_Zxcvbn() = default;
        Checker_Zxcvbn(std::string password): password_(password), entropy_(0.0), c_(password_.c_str()) {
            entropy_ = check_zxcbn_entropy();
        };
        double check_zxcbn_entropy();
        void check_zxcbn_dict();
        void check_zxcbn_crack();
};

#endif //PASSWORDCHECKER_CHECKERZXCVBN_H_