#pragma once

#include <string>

#include "DiagnosticTool.hpp"
#include "DiagnosticResult.hpp"

namespace df {
    /**
     * @brief
     */
    class PingTool: public DiagnosticTool {
    private:
        int packetCount;
    public:
        //Constructors
        /**
         * @brief
         */
        PingTool();
        /**
         * @brief
         * 
         * @param
         * @param
         */
        PingTool(
            int packetCount,
            int timeout
        );

        //Destructor
        /**
         * @brief
         */
        ~PingTool() override = default;

        //Setters
        /**
         * @brief
         * 
         * @param
         */
        void setPacketCount(int packetCount);

        //Getters
        /**
         * @brief
         * 
         * @return
         */
        int getPacketCount() const;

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