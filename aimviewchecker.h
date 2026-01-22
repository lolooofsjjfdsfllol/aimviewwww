#pragma once

#include <vector>
#include <string>
#include <algorithm>
#include "../globals.h"

namespace AimViewChecker
{
    inline std::vector<std::string> aimviewers;
    inline std::string debugInfo = "";
    
    inline void CheckAimViewers()
    {
        std::vector<std::string> currentAimviewers;
        debugInfo = "";
        
        try
        {
            auto replicatedStorage = Globals::Roblox::DataModel.FindFirstChild("ReplicatedStorage");
            if (!replicatedStorage.address)
            {
                debugInfo = "ReplicatedStorage not found";
                aimviewers = currentAimviewers;
                return;
            }
            
            // Find the AIMVIEWER_REQUESTS folder
            auto aimviewerRequests = replicatedStorage.FindFirstChild("AIMVIEWER_REQUESTS");
            if (!aimviewerRequests.address)
            {
                debugInfo = "AIMVIEWER_REQUESTS folder not found";
                aimviewers = currentAimviewers;
                return;
            }
            
            auto localPlayerName = Globals::Roblox::LocalPlayer.Name();
            debugInfo = "Checking for aimviewers... LocalPlayer: " + localPlayerName;
            
            // Check all children in AIMVIEWER_REQUESTS
            auto children = aimviewerRequests.GetChildren();
            debugInfo += " | Children count: " + std::to_string(children.size());
            
            for (const auto& child : children)
            {
                std::string childClass = child.Class();
                std::string childName = child.Name();
                
                debugInfo += " | Found: " + childName + " (" + childClass + ")";
                
                // Check if it's a StringValue
                if (childClass == "StringValue")
                {
                    // The NAME is the target (person being viewed)
                    // The VALUE is the viewer (person doing the viewing)
                    
                    // Check if the name matches our player (we are being viewed)
                    if (childName == localPlayerName)
                    {
                        // Read the value to get who is viewing us
                        try
                        {
                            uintptr_t valuePtr = Memory->read<uintptr_t>(child.address + offsets::Value);
                            if (valuePtr)
                            {
                                std::string viewerName = Memory->readString(valuePtr);
                                debugInfo += " -> Viewer: " + (viewerName.empty() ? "(empty)" : viewerName);
                                
                                // Only add if viewer name is not empty and not us
                                if (!viewerName.empty() && viewerName != localPlayerName)
                                {
                                    currentAimviewers.push_back(viewerName);
                                    debugInfo += " [MATCH!]";
                                }
                                else if (viewerName.empty())
                                {
                                    // Someone is aimviewing but we can't get their name
                                    currentAimviewers.push_back("Unknown (unable to find username)");
                                    debugInfo += " [EMPTY - ADDED AS UNKNOWN]";
                                }
                            }
                            else
                            {
                                debugInfo += " -> No value ptr";
                            }
                        }
                        catch (...)
                        {
                            debugInfo += " -> Error reading value";
                        }
                    }
                    else
                    {
                        debugInfo += " -> Not our name";
                    }
                }
            }
        }
        catch (...)
        {
            debugInfo = "Exception in CheckAimViewers";
        }
        
        // Update the aimviewers list
        aimviewers = currentAimviewers;
    }
    
    inline void StartAimViewChecker()
    {
        // Initial check
        CheckAimViewers();
    }
}

inline void AimViewCheckerLoop()
{
    // Do an immediate check first
    AimViewChecker::CheckAimViewers();
    
    while (true)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); // Check every 500ms
        AimViewChecker::CheckAimViewers();
    }
}
