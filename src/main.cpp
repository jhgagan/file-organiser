#include "cli.hpp"
#include <iostream>

int main( int argc, char* argv[])
{
    CliOptions opts = parse_args(argc, argv);

    switch (opts.command){
        case Command::Help:
            print_usage();
            std::cout<<std::endl;
            return 0;

        case Command::Run:
            std::cout<<"Running organiser ( dry_run =" << opts.dry_run << " )\n";
        break;

        case Command::Search:
            std::cout<<"Searching for: " << opts.query <<" \n";
        break;

        case Command::Recent:
            std::cout<<"Searching recent: "<< opts.recent_limit <<"\n";
        break;

        case Command::Undo:
            if( opts.undo_last_batch ) {
                std::cout<<"Undo last batch \n";
            } else {
                std::cout<<"Undo Id: "<< *opts.undo_move_id << "\n";
            }
        break;

        default:
            std::cerr<<"ERROR: "<<opts.error_message<<"\n";
            print_usage();
            std::cout<<std::endl;
            return 1;
    }
    return 0;
}