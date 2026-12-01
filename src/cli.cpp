#include "cli.hpp"
#include <iostream>
#include <string_view>

// Function Definitons
CliOptions parse_args(int argc, char* argv[])
{
    CliOptions opts;
    
    // Guard clause
    if(argc <2)
    {
        opts.command = Command::Help;
        return opts;
    }

    std::string_view cmd = argv[1];
    
    // Branch on cmd
    if ( cmd == "--help" || cmd == "-h" ){      // Help
    
        opts.command = Command::Help;
    
    } else if ( cmd == "run" ) {                // Run , dry run
        
        for( int i = 2 ; i <= argc -1 ; i++ )
        {
            if ( std::string_view(argv[i]) == "--dry-run" ){
                opts.dry_run = true;
            } else {                            // Invalid command
                opts.command = Command::Invalid;
                opts.error_message = "Unknown option for run: " + std::string(argv[i]);
                return opts;
            }
        }

        opts.command = Command::Run;
    
    } else if ( cmd == "search") {              // Search
        // if the 3rd argument for search, i.e., filename is not given then 
        if ( argc < 3){                         // Invalid search
            opts.command = Command::Invalid;
            opts.error_message = "search requires a query";
        } else {                                // Valid search
            opts.command =  Command::Search;
            opts.query = argv[2];
        }
    
    } else if ( cmd == "recent") {              // Recents
    
        if( argc >= 3 ) {
            try{
                int val = std::stoi(argv[2]);
                if( val >= 1){ 
                    opts.recent_limit = val;
                }
                else
                {
                    opts.command = Command::Invalid;
                    opts.error_message = "recent limit can't be negative";
                    return opts;
                }
            } catch (const std::exception& e) {
                opts.command = Command::Invalid;
                opts.error_message = "Invalid argument to recent";
                return opts;
            }
        } 
        opts.command = Command::Recent;
    
    } else if ( cmd == "undo") {                // Undo

        if( argc < 3 ) {                        // Invalid Usage
            opts.command = Command::Invalid;
            opts.error_message = "undo require a undo ID or --last-batch";
            return opts;
        } else if ( std::string_view(argv[2]) == "--last-batch" ){// Valid Usage
            opts.undo_last_batch = true;
        } else {
            try{
                int val = std::stoi(argv[2]);
                if(val >= 1) {
                    opts.undo_move_id = val;
                } else {
                    opts.command = Command::Invalid;
                    opts.error_message = "Invalid Undo ID";
                    return opts;
                }
            } catch (const std::exception& e) {
                opts.command = Command::Invalid;
                opts.error_message = " Invalid argument for undo ID";
                return opts;
            }
        }
        opts.command = Command::Undo;
    
    } else {                                    // Unknown command
        opts.command = Command::Invalid;
        opts.error_message = "Unknown command";
    }
    return opts;
}

void print_usage(){
    std::cout<<"Available commands: run [--dry-run], search <query>, recent [N], undo [--last-batch | <id>]";
}