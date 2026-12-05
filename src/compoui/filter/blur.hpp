#pragma once
#include "../value/value.hpp"
#include "filter.hpp"
#include <cmath>
#include <memory>

namespace CUI::Filter {
    class Blur : public Filter {
        static unsigned int program;
        static const char* fragmentSource;
        float lastSigma = NAN;
        unsigned int weightsTex = 0;
    public:
        Val<float> sigma;
        bool clip;
        Blur(Val<float> sigma, bool clip)
         : Filter(program, fragmentSource), sigma(sigma), clip(clip) { }

        std::vector<Step> getSteps() override;
    };
}

namespace CUI::Factories {
    /// Gaussian blur filter
    /// @param sigma The strength of the blur. The higher it is, the blurrier the output will get.
    /// @param clip If false, the ouput can extend past the input to provide smooth edges. If true, it will be clipped.
    inline std::shared_ptr<Filter::Blur> Blur(Val<float> sigma, bool clip = false) {
        return std::make_shared<Filter::Blur>(sigma, clip);
    }
}