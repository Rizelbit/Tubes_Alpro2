#include "command.h"

command_state FindState(Word command) {
    if (isWordStrEqual(command, "REGISTER")) return COMMAND_REGISTER;
    if (isWordStrEqual(command, "LOGIN")) return COMMAND_LOGIN;
    if (isWordStrEqual(command, "LOGOUT")) return COMMAND_LOGOUT;
    if (isWordStrEqual(command, "QUIT")) return COMMAND_QUIT;
    if (isWordStrEqual(command, "POST")) return COMMAND_POST;
    if (isWordStrEqual(command, "PROFILE")) return COMMAND_PROFILE;
    if (isWordStrEqual(command, "VIEW_POST")) return COMMAND_VIEWPOST;
    if (isWordStrEqual(command, "DELETE_POST")) return COMMAND_DELETE_POST;
    if (isWordStrEqual(command, "CREATE_SUBGRODDIT")) return COMMAND_CREATE_SUBGRODDIT;
    if (isWordStrEqual(command, "VIEW_SUBGRODDIT")) return COMMAND_VIEW_SUBGRODDIT;
    if (isWordStrEqual(command, "COMMENT")) return COMMAND_COMMENT;
    if (isWordStrEqual(command, "DELETE_COMMENT")) return COMMAND_DELETE_COMMENT;
    if (isWordStrEqual(command, "UPVOTE_POST")) return COMMAND_UPVOTE_POST;
    if (isWordStrEqual(command, "DOWNVOTE_POST")) return COMMAND_DOWNVOTE_POST;
    if (isWordStrEqual(command, "UNDO_VOTE_POST")) return COMMAND_UNDOVOTE_POST;
    if (isWordStrEqual(command, "UPVOTE_COMMENT")) return COMMAND_UPVOTE_COMMENT;
    if (isWordStrEqual(command, "DOWNVOTE_COMMENT")) return COMMAND_DOWNVOTE_COMMENT;
    if (isWordStrEqual(command, "UNDO_VOTE_COMMENT")) return COMMAND_UNDOVOTE_COMMENT;
    if (isWordStrEqual(command, "FOLLOW")) return COMMAND_FOLLOW;
    if (isWordStrEqual(command, "UNFOLLOW")) return COMMAND_UNFOLLOW;
    if (isWordStrEqual(command, "FOLLOWERS")) return COMMAND_FOLLOWERS;
    if (isWordStrEqual(command, "FOLLOWING")) return COMMAND_FOLLOWING;
    if (isWordStrEqual(command, "SAVE")) return COMMAND_SAVE;
    if (isWordStrEqual(command, "LOAD")) return COMMAND_LOAD;
    return COMMAND_INVALID;
}

void InputCommand() {
    STARTWORD();

    command_state now_command = FindState(currentWord);

    switch (now_command) {
        case COMMAND_REGISTER:
        case COMMAND_LOGIN:
        case COMMAND_LOGOUT:
        case COMMAND_QUIT:
        case COMMAND_PROFILE:
        case COMMAND_POST:
        case COMMAND_VIEWPOST:
        case COMMAND_DELETE_POST:
        case COMMAND_CREATE_SUBGRODDIT:
        case COMMAND_VIEW_SUBGRODDIT:
        case COMMAND_COMMENT:
        case COMMAND_DELETE_COMMENT:
        case COMMAND_UPVOTE_POST:
        case COMMAND_DOWNVOTE_POST:
        case COMMAND_UNDOVOTE_POST:
        case COMMAND_UPVOTE_COMMENT:
        case COMMAND_DOWNVOTE_COMMENT:
        case COMMAND_UNDOVOTE_COMMENT:
        case COMMAND_FOLLOW:
        case COMMAND_UNFOLLOW:
        case COMMAND_FOLLOWERS:
        case COMMAND_FOLLOWING:
        case COMMAND_SAVE:
        case COMMAND_LOAD:
        case COMMAND_INVALID:
            {
                printf("Command tidak valid sama sekali!\n\n");
                break;
            }
    }

}