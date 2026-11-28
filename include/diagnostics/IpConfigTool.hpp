#pragma once
#include <string>
#include "DiagnosticTool.hpp"
#include "DiagnosticResult.hpp"

namespace df {
    class IpConfigTool : public DiagnosticTool {
    private:
        bool showDetailedInfo;
    public:
        //Constructors
        /**
         * @brief
         */
        IpConfigTool();
        /**
         * @brief
         * 
         * @param
         */
        IpConfigTool(bool showDetailedInfo);

        //Destructor
        /**
         * @brief
         */
        ~IpConfigTool() override = default;

        //Setter
        /**
         * @brief
         * 
         * @param
         */
        void setShowDetailedInfo(bool showDetailedInfo);

        //Getter
        /**
         * @brief
         * 
         * @return
         */
        bool getShowDetailedInfo() const;

        //Methods
        /**
         * @brief
         * 
         * @param
         */
        DiagnosticResult execute(const std::string& target) override;
    protected:
        /**
         * @brief
         * 
         * @param
         */
        DiagnosticResult parseResult(const std::string& rawOutput) override;
    };
}