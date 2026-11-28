#pragma once
#include <string>
#include "DiagnosticTool.hpp"
#include "DiagnosticResult.hpp"

namespace df {
    /**
     * @brief
     */
    class TracerouteTool : public DiagnosticTool {
    private:
        int maxHops;
        bool resolveHostnames;
    public:
        //Constructors
        /**
         * @brief
         */
        TracerouteTool();
        /**
         * @brief
         * 
         * @param
         * @param
         * @param
         */
        TracerouteTool(
            int maxHops, 
            bool resolveHostnames,
            int timeout
        );

        //Destructor
        /**
         * @brief
         */
        ~TracerouteTool() override = default;

        //Setters
        /**
         * @brief
         * 
         * @param
         */
        void setMaxHops(int maxHops);
         /**
         * @brief
         * 
         * @param
         */
        void setResolveHostnames(bool resolveHostnames);

        //Getters
        /**
         * @brief
         * 
         * @return
         */
        int getMaxHops() const;
         /**
         * @brief
         * 
         * @return
         */
        bool getResolveHostnames() const;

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