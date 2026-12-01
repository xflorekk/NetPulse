#pragma once
#include <string>

namespace df{
    /**
     * @brief
     */
    class DiagnosticResult {
    private:
        std::string toolName;
        std::string target;
        std::string status;
        std::string output;
        std::string timestamp;
    public:
        //Constructors
        DiagnosticResult();
        DiagnosticResult(
            std::string toolName,
            std::string target,
            std::string status,
            std::string output,
            std::string timeStamp
        );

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
        void setTarget(std::string target);
        /**
         * @brief
         * 
         * @param
         */
        void setStatus(std::string status);
        /**
         * @brief
         * 
         * @param
         */
        void setOutput(std::string output);
         /**
         * @brief
         * 
         * @param
         */
        void setTimestamp(std::string timestamp);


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
        std::string getTarget() const;
         /**
         * @brief
         * 
         * @return
         */
        std::string getStatus() const;
         /**
         * @brief
         * 
         * @return
         */
        std::string getOutput() const;
         /**
         * @brief
         * 
         * @return
         */
        std::string getTimestamp() const;

        //
        /**
         * @brief
         * 
         * @returns
         */
        bool isSuccessful() const;        
    };
}