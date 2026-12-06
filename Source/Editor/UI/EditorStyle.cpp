#include "EditorStyle.h"

#include <SSB/UI/Immediate.h>

namespace SSB::Editor {
void EditorStyle::Apply() {
    SSB::UI::Immediate::StyleColorsDark();
}
}
