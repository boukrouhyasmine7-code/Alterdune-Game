#include "ActAction.h"

ActAction::ActAction() : id(""), text(""), mercyImpact(0) {}

ActAction::ActAction(const std::string& id, const std::string& text, int mercyImpact)
    : id(id), text(text), mercyImpact(mercyImpact) {}

const std::string& ActAction::getId() const { return id; }
const std::string& ActAction::getText() const { return text; }
int ActAction::getMercyImpact() const { return mercyImpact; }

void ActAction::setId(const std::string& s) { id = s; }
void ActAction::setText(const std::string& s) { text = s; }
void ActAction::setMercyImpact(int m) { mercyImpact = m; }
