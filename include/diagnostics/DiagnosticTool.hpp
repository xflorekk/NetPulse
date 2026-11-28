#pragma once
#include <string>
#include "DiagnosticResult.hpp"

namespace df {
    /**
     * @brief
     */
    class DiagnosticTool {
    private:
        std::string toolName;
        int timeout;
    public:
        //Constructors
        /**
         * @brief
         */
        DiagnosticTool();
        /**
         * @brief
         * 
         * @param
         * @param
         */
        DiagnosticTool(
            std::string toolName,
            int timeout
        );

        //Destructors
        /**
         * @brief
         */
        virtual ~DiagnosticTool() = default;

        //Setters
        /**
         * @brief 
         * 
         * @param
         */
        void setToolName(std::string toolName);
        /**
         * @brief 
         * 
         * @param
         */
        void setTimeout(int timeout);

        //Getters
        /**
         * @brief
         * 
         * @return
         */
        std::string getToolName() const;
        /**
         * @brief
         * 
         * @return
         */
        int getTimeout() const;

        //Methods
        /**
         * @brief
         */
        virtual DiagnosticResult execute(const std::string& target) = 0;
    protected:
        /**
         * @brief
         */
        virtual DiagnosticResult parseResult(const std::string& rawOutput) = 0;
    };
}