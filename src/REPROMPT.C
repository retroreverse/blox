/***************************************************************************
 *                                                                         *
 *   REPROMPT.C                                                            *
 *                                                                         *
 *   Message helper for Blox.  msgreprompt() sends a message from          *
 *   the .MSG file and then puts the player back at the prompt of the      *
 *   state being played.                                                   *
 *                                                                         *
 **************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

/*
Sends message number msgno (with its arguments) to the player, takes the
rest of the input line away with cncall() and re-displays the prompt of his
current substate.
*/
void msgreprompt(           /* send a message, then re-prompt       */
                 int msgno, /*   message number in the .MSG file    */
                 ...)       /*   arguments for the message's %s etc */
{
  va_list ap;

  va_start(ap, msgno);
  vprfmsg(msgno, ap);
  cncall();
  show_prompt(usrptr->substt);
}
