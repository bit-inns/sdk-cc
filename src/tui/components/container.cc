#include "sdk/tui/components/container.h"

#include "sdk/tui/dom/container.h"


namespace sdk::tui
{
  

container::container() : component() {}


hbox::hbox() : container() {
  n_ = new dom::hbox();
}


vbox::vbox() : container() {
  n_ = new dom::vbox();
}


gridbox::gridbox() : container() {
  n_ = new dom::gridbox();
}


} // namespace sdk::tui