#pragma once

#include <glm/glm.hpp>

#include <cereal/types/polymorphic.hpp>



class ISurface : public IElement {
    static constexpr float h = 0.01f;

public:
    Event<> SurfaceChanged;

    virtual glm::vec3 Evaluate(float u, float v) const = 0;

    /**
     * Returns the normal of the surface at a given parameter.
     * This default implementation calculates the normal in a numeric fashion (with 0.01 delta),
     * so it is not precise and derived classes should override this.
     * @param u The u parameter
     * @param v The v parameter
     * @return The normal at the (u, v) parameter
     */
    virtual glm::vec3 EvaluateNormal(float u, float v) const {
        glm::vec3 c = Evaluate(u, v);
        glm::vec3 du = Evaluate(u + h, v);
        glm::vec3 dv = Evaluate(u, v + h);

        glm::vec3 du_dx = du - c;
        glm::vec3 dv_dx = dv - c;

        glm::vec3 normal = glm::normalize(glm::cross(dv_dx, du_dx));
        return normal;
    }

    virtual glm::vec3 EvaluatePartialDerivativeU(float u, float v) const {
        return (Evaluate(u + h, v) - Evaluate(u - h, v)) / (2.0f * h);
    }

    virtual glm::vec3 EvaluatePartialDerivativeV(float u, float v) const {
        return (Evaluate(u, v + h) - Evaluate(u, v - h)) / (2.0f * h);
    }

    virtual glm::vec3 EvaluateSecondPartialDerivativeU(float u, float v) const {
        return (Evaluate(u + h, v) - 2.0f * Evaluate(u, v) + Evaluate(u - h, v)) / (h * h);
    }

    virtual glm::vec3 EvaluateSecondPartialDerivativeV(float u, float v) const {
        return (Evaluate(u, v + h) - 2.0f * Evaluate(u, v) + Evaluate(u, v - h)) / (h * h);
    }

    virtual glm::vec3 EvaluateSecondPartialDerivativeUV(float u, float v) const {
        return (Evaluate(u + h, v + h) - Evaluate(u + h, v - h) - Evaluate(u - h, v + h) + Evaluate(u - h, v - h)) / (4.0f * h * h);
    }

    virtual float EvaluateIsoCurveCurvatureU(float u, float v) const {
        glm::vec3 ru(0.0f);
        glm::vec3 ruu(0.0f);

        ru = EvaluatePartialDerivativeU(u, v);
        ruu = EvaluateSecondPartialDerivativeU(u, v);

        float speed = glm::length(ru);
        if (speed < 1e-6f) return 0.0f; // Szinguláris pont védelem

        glm::vec3 cross_prod = glm::cross(ru, ruu);
        return glm::length(cross_prod) / (speed * speed * speed);
    }

    virtual float EvaluateIsoCurveCurvature(float u, float v) const {
        glm::vec3 ru(0.0f);
        glm::vec3 ruu(0.0f);

        ru = EvaluatePartialDerivativeV(u, v);
        ruu = EvaluateSecondPartialDerivativeV(u, v);

        float speed = glm::length(ru);
        if (speed < 1e-6f) return 0.0f; // Szinguláris pont védelem

        glm::vec3 cross_prod = glm::cross(ru, ruu);
        return glm::length(cross_prod) / (speed * speed * speed);
    }

    // --- 2. Gauss-görbület (Gaussian Curvature K = (LN - M^2) / (EG - F^2)) ---
    virtual float EvaluateGaussianCurvature(float u, float v) const {
        // Első- és másodrendű deriváltak
        glm::vec3 ru = EvaluatePartialDerivativeU(u, v);
        glm::vec3 rv = EvaluatePartialDerivativeV(u, v);
        glm::vec3 ruu = EvaluateSecondPartialDerivativeU(u, v);
        glm::vec3 rvv = EvaluateSecondPartialDerivativeV(u, v);
        glm::vec3 ruv = EvaluateSecondPartialDerivativeUV(u, v);

        // Első alapforma nevezője: EG - F^2 = ||ru x rv||^2
        glm::vec3 normal_cross = glm::cross(ru, rv);
        float eg_minus_f2 = glm::dot(normal_cross, normal_cross);

        if (eg_minus_f2 < 1e-8f) return 0.0f; // Elfajult pont (pl. csúcs vagy szingularitás)

        float norm_len = std::sqrt(eg_minus_f2);
        glm::vec3 n = normal_cross / norm_len; // Egységnyi felületi normális

        // Második alapforma együtthatói (L, M, N)
        float L = glm::dot(ruu, n);
        float M = glm::dot(ruv, n);
        float N = glm::dot(rvv, n);

        // K = (LN - M^2) / (EG - F^2)
        return (L * N - M * M) / eg_minus_f2;
    }

    virtual ~ISurface() override = default;
};