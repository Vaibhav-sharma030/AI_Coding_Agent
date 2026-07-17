#include <cstdlib>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;


// Read Tool implementation
std::string read_file(const std::string& path)
{
    std::ifstream file(path);

    if(!file.is_open())
    {
        return "Error: Cannot open file";
    }


    std::stringstream buffer;

    buffer << file.rdbuf();
    return buffer.str();
}


// Write Tool implementation
std::string write_file(
    const std::string& path,
    const std::string& content)
{
    std::ofstream file(path);

    if(!file.is_open())
        return "Error: Cannot create file";

    file << content;

    return "File written successfully";
}


// Bash Tool implementation
std::string run_bash(
    const std::string& command)
{
    char buffer[256];

    std::string result;

    FILE* pipe =
        _popen((command + " 2>&1").c_str(),"r");

    if(!pipe)
        return "Error: Failed to execute command";

    while(fgets(buffer,sizeof(buffer),pipe))
    {
        result += buffer;
    }

    _pclose(pipe);

    if(result.empty())
    {
        return "Command executed successfully.";
    }

    return result;
}


json execute_tool(json tool)
{
    std::string tool_name = tool["function"]["name"];

    json args = json::parse(tool["function"]["arguments"].get<std::string>());

    if(tool_name=="Read")
    {
        std::string path = args["file_path"];

        std::string content = read_file(path);

        return {
            {"role", "tool"},
            {"tool_call_id", tool["id"]},
            {"content", content}
        };
    }

    else if(tool_name=="Write")
    {
        std::string path =
            args["file_path"];

        std::string content =
            args["content"];

        return {

            {"role","tool"},
            {"tool_call_id",tool["id"]},
            {"content",
            write_file(path,content)}

        };
    }

    else if(tool_name=="Bash")
    {
        std::string command =
            args["command"];

        return {

            {"role","tool"},
            {"tool_call_id",tool["id"]},
            {"content",
            run_bash(command)}

        };
    }

    return {
        {"role", "tool"},
        {"tool_call_id", tool["id"]},
        {"content", "Unknown tool"}

    };

}



// LLM calling 
json call_llm(json messages)
{
    const char* key = std::getenv("OPENROUTER_API_KEY");

    std::string api_key = key ? key : "";

    json body =
    {
        {"model", "poolside/laguna-xs-2.1:free"},
        {"messages", messages},

        {"tools", json::array({
            {
                {"type", "function"},
                {"function", {
                    {"name", "Read"},
                    {"description", "Read and return the contents of a file"},
                    {"parameters", {
                        {"type", "object"},
                        {"properties", {
                            {"file_path", {
                                {"type", "string"},
                                {"description", "The path to the file to read"}
                            }}
                        }},
                        {"required", json::array({"file_path"})}
                    }}
                }}
            } ,
            {
                {"type", "function"},
                {"function", {
                    {"name", "Write"},
                    {"description", "Write content to a file"},
                    {"parameters", {
                        {"type", "object"},
                        {"properties", {
                            {"file_path", {
                                {"type", "string"},
                                {"description", "The path to the file to write"}
                            }},
                            {"content", {
                                {"type", "string"},
                                {"description", "The content to write to the file"}
                            }}
                        }},
                        {"required", json::array({"file_path", "content"})}
                    }}
                }}
            } , 
            {
                {"type", "function"},
                {"function", {
                    {"name", "Bash"},
                    {"description", "Execute a Windows shell command and return its stdout"},
                    {"parameters", {
                        {"type", "object"},
                        {"properties", {
                            {"command", {
                                {"type", "string"},
                                {"description", "The command to execute"}
                            }}
                        }},
                        {"required", json::array({"command"})}
                    }}
                }}
            }
        })}

    };


    auto response =
        cpr::Post(

            cpr::Url{
            "https://openrouter.ai/api/v1/chat/completions"
            },


            cpr::Header{

            {"Authorization",
            "Bearer "+api_key},


            {"Content-Type",
            "application/json"}

            },


            cpr::Body{
            body.dump()
            }

        );

    if(response.text.empty())
    {
        std::cerr << "Empty response from API!" << std::endl;
        std::cerr << "Status: " << response.status_code << std::endl;
        exit(1);
    }

    return json::parse(response.text);

}



int main(int argc,char* argv[])
{
    if(argc < 3)
    {
        std::cerr << "Usage: ClaudeCode -p \"prompt\"\n";
        return 1;
    }

    std::string prompt = argv[2];

    json messages =
    {
        {
            {"role","system"},
            {"content",
            "You are running on Windows. "
            "When using the Bash tool, generate Windows CMD commands such as dir, type, cd, copy, move, del, mkdir, rmdir, etc. "
            "Do not use Linux commands like ls, cat, rm or pwd."}
        },

        {
            {"role", "user"},
            {"content", prompt}
        }

    };


    while(true)
    {
        json result = call_llm(messages);

        auto message = result["choices"][0]["message"];

        messages.push_back(message);

        if(!message.contains("tool_calls"))
        {
            if(message.contains("content") && !message["content"].is_null())
            {
                std::cout << message["content"].get<std::string>() << std::endl;
            }

            break;
        }

        for(auto &tool : message["tool_calls"])
        {
            json tool_result = execute_tool(tool);

            messages.push_back( tool_result );
        }

    }

    return 0;
}