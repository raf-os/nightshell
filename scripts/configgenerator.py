#!/usr/bin/env python3
# pyright: reportUnusedCallResult=false
# pyright: reportUnusedVariable=false
#
from __future__ import annotations

import argparse
import json
import subprocess
import sys
import xml.etree.ElementTree as ET
from abc import ABCMeta
from dataclasses import dataclass, field
from enum import StrEnum
from pathlib import Path
from typing import cast, override

type JsonValue = (
  str | int | float | bool | None | list[JsonValue] | dict[str, JsonValue]
)
type JsonArray = list[JsonValue]
type JsonObject = dict[str, JsonValue]


def toLowerCamelCase(s: str) -> str:
  return s[:1].lower() + s[1:]


def toUpperCamelCase(s: str) -> str:
  return s[:1].upper() + s[1:]


def toIndentedBlock(block: list[str], indentation: int) -> str:
  if len(block) == 0:
    return ""
  indentStr = "\t" * indentation
  return indentStr + (f"\n{indentStr}".join(block))


class ConsoleColor(StrEnum):
  BLACK = "30"
  RED = "31"
  GREEN = "32"
  YELLOW = "33"
  BLUE = "34"


def console_colored(text: str, color: ConsoleColor) -> str:
  return f"\033[{color}m{text}\033[0m"


def print_color(text: str, color: ConsoleColor) -> None:
  print(console_colored(text, color))


class BaseType(metaclass=ABCMeta):
  name: str

  @property
  def default_json(self) -> JsonValue: ...

  def imports(self) -> list[str]:
    return []


class StringType(BaseType):
  name: str = "QString"

  @property
  @override
  def default_json(self) -> str:
    return ""

  @override
  def imports(self) -> list[str]:
    return ["QString"]


class IntType(BaseType):
  name: str = "int"

  @property
  @override
  def default_json(self) -> int:
    return 0


class RealType(BaseType):
  name: str = "qreal"

  @override
  def imports(self) -> list[str]:
    return ["QtTypes"]

  @property
  @override
  def default_json(self) -> float:
    return 0.0


class BoolType(BaseType):
  name: str = "bool"

  @property
  @override
  def default_json(self) -> bool:
    return False


def get_type_from_str(type: str) -> BaseType:
  match type:
    case "string":
      return StringType()
    case "int":
      return IntType()
    case "real":
      return RealType()
    case "bool":
      return BoolType()
    case _:
      raise ValueError(f"Invalid type value: {type}")


@dataclass
class Property:
  name: str
  type: BaseType
  parent: Node
  default: str | None = None

  def __init__(self, name: str, type: BaseType, parent: Node) -> None:
    self.name = name
    self.type = type
    self.parent = parent

  @property
  def default_as_json(self) -> JsonValue:
    if self.default is None:
      return self.type.default_json

    match self.type:
      case StringType():
        return self.default.strip('"')
      case BoolType():
        return self.default == "true"
      case IntType():
        return int(self.default)
      case RealType():
        return float(self.default)
      case _:
        return None

  @property
  def bindable_variable(self) -> str:
    return f"b_{toLowerCamelCase(self.name)}"

  @property
  def bindable_method(self) -> str:
    return f"bindable{toUpperCamelCase(self.name)}"

  @property
  def signal_method(self) -> str:
    return f"{toLowerCamelCase(self.name)}Changed"

  @property
  def qproperty_macro(self) -> str:
    return f"Q_PROPERTY({self.type.name} {self.name} READ default WRITE default NOTIFY {self.signal_method} BINDABLE {self.bindable_method})"

  @property
  def bindable_macro(self) -> str:
    if self.default is None:
      return f"Q_OBJECT_BINDABLE_PROPERTY({self.parent.name}, {self.type.name}, {self.bindable_variable}, &{self.parent.name}::{self.signal_method})"
    else:
      return (
        "Q_OBJECT_BINDABLE_PROPERTY_WITH_ARGS"
        f"({self.parent.name}, {self.type.name}, {self.bindable_variable}, {self.default}, &{self.parent.name}::{self.signal_method})"
      )

  @property
  def signal(self) -> str:
    return f"void {self.signal_method}();"

  @property
  def declaration(self) -> str:
    return f"[[nodiscard]] QBindable<{self.type.name}> {self.bindable_method}();"

  @property
  def implementation(self) -> str:
    return (
      f"QBindable<{self.type.name}> {self.parent.name}::{self.bindable_method}() {{\n"
      f"\treturn &{self.bindable_variable};\n"
      "}"
    )


@dataclass
class CompiledNode:
  header: list[str] = field(default_factory=list)
  body: list[str] = field(default_factory=list)


@dataclass
class Node:
  name: str
  document: Document
  parent: Node | None = None
  children: list[Node] = field(default_factory=list)
  properties: list[Property] = field(default_factory=list)

  def append_child(self, child: Node) -> None:
    self.children.append(child)

  def append_prop(self, prop: Property) -> None:
    self.properties.append(prop)

  def compile_declarative(self, comp_data: CompiledNode) -> CompiledNode:
    for child in self.children:
      child.compile_declarative(comp_data)

    hdata: str = (
      f"struct QML{self.name} {{\n"
      f"\tQ_GADGET\n"
      f"\tQML_FOREIGN({'::'.join(self.document.namespace + [self.name])})\n"
      f"\tQML_NAMED_ELEMENT({self.name})\n"
      f'\tQML_UNCREATABLE("")\n'
      "};"
    )
    comp_data.header.append(hdata)
    return comp_data

  def compile(self, comp_data: CompiledNode) -> CompiledNode:
    qmacros: list[str] = []
    node_getters: list[str] = []
    prop_getters: list[str] = []
    getter_impl: list[str] = []
    prop_bindable_macros: list[str] = []
    signals: list[str] = []
    private_members: list[str] = []

    for child in self.children:
      child.compile(comp_data)

      qmacros.append(child.qproperty_macro)
      node_getters.append(child.declaration)
      getter_impl.append(child.implementation)
      private_members.append(child.private_member)

    for prop in self.properties:
      qmacros.append(prop.qproperty_macro)
      prop_getters.append(prop.declaration)
      getter_impl.append(prop.implementation)
      signals.append(prop.signal)
      prop_bindable_macros.append(prop.bindable_macro)

    hdef: str = f"class {self.name} : public QObject {{\nQ_OBJECT\n"
    hdef += toIndentedBlock(qmacros, 1)
    hdef += "\n\npublic:\n"
    hdef += toIndentedBlock(node_getters + prop_getters, 1)
    if len(signals) > 0:
      hdef += "\n\nsignals:\n"
      hdef += toIndentedBlock(signals, 1)
    hdef += "\n\nprivate:\n"
    p: list[str] = []
    if len(private_members) > 0:
      p.append(toIndentedBlock(private_members, 1))
    if len(prop_bindable_macros) > 0:
      p.append(toIndentedBlock(prop_bindable_macros, 1))

    if len(p) > 0:
      hdef += "\n".join(p)

    hdef += "\n};"

    comp_data.header.append(hdef)
    comp_data.body += getter_impl
    return comp_data

  @property
  def variable_name(self) -> str:
    return f"m_{toLowerCamelCase(self.name)}"

  @property
  def private_member(self) -> str:
    return f"{self.name} {self.variable_name};"

  @property
  def qproperty_macro(self) -> str:
    return f"Q_PROPERTY({'::'.join(self.document.namespace + [self.name])} *{toLowerCamelCase(self.name)} READ {toLowerCamelCase(self.name)} CONSTANT)"

  @property
  def declaration(self) -> str:
    return f"[[nodiscard]] {self.name} *{toLowerCamelCase(self.name)}();"

  @property
  def implementation(self) -> str:
    if not self.parent:
      return ""
    return (
      f"{self.name} *{self.parent.name}::{toLowerCamelCase(self.name)}() {{\n"
      f"\treturn &{self.variable_name};\n"
      "}"
    )


@dataclass
class CompiledDocument:
  header: str = ""
  body: str = ""


class Document:
  name: str
  headerref: str
  namespace: list[str]
  imports: list[str]
  nodes: list[Node]

  def __init__(self, name: str, headerref: str, namespace: list[str]):
    self.name = name
    self.namespace = namespace
    self.imports = ["QObject", "QProperty"]
    self.nodes = []
    self.headerref = headerref

  @property
  def prefix_str(self) -> str:
    return f"gen_{toLowerCamelCase(self.name)}_model"

  def check_import(self, prop: Property) -> None:
    for imp in prop.type.imports():
      if imp not in self.imports:
        self.imports.append(imp)
    return

  def append_node(self, node: Node) -> None:
    self.nodes.append(node)
    return

  def wrapped_content_ns(self, body: str) -> str:
    nstr = "::".join(self.namespace)
    if len(self.namespace) > 0:
      return f"namespace {nstr} {{\n{body}\n}} // namespace {nstr}"
    return body

  def compile_main_class_getter_body(self) -> str:
    impls: list[str] = []
    bstr = f'#include "{self.headerref}"\n\n'
    for node in self.nodes:
      impls.append(
        (
          f"{node.name} *{self.name}::{toLowerCamelCase(node.name)}() {{\n"  #
          f"\treturn &{node.variable_name};\n"
          "}"
        )
      )
    bstr += self.wrapped_content_ns("\n".join(impls))
    return bstr

  def compile_include_defs(self) -> str:
    qprops: list[str] = []
    getters: list[str] = []
    members: list[str] = []
    for node in self.nodes:
      lname = toLowerCamelCase(node.name)
      qprops.append(
        f"Q_PROPERTY({'::'.join(self.namespace + [node.name])} *{lname} READ {lname} CONSTANT) "
      )
      getters.append(f"[[nodiscard]] {node.name} *{lname}(); \\")
      members.append(f"{node.private_member}")
    dstr = f"#define NS_GENERATED_{self.name.upper()}_MACRO \\\n"
    dstr += "\\\n".join(qprops) + "\\\n"
    dstr += "public: \\\n"
    dstr += "\n".join(getters)
    dstr += "\nprivate: \\\n"
    dstr += " \\\n".join(members)
    return dstr + "\n"

  def compile_declarative(self) -> CompiledDocument:
    hstr: str = (
      "#pragma once\n\n"
      "#include <QObject>\n"
      "#include <QtQmlIntegration/qqmlintegration.h>\n\n"
      f'#include "{self.headerref}"\n'
    )
    comp_data = CompiledNode()
    for node in self.nodes:
      node.compile_declarative(comp_data)

    hstr += "\n" + self.wrapped_content_ns("\n\n".join(comp_data.header))

    bstr = f'#include "qml_{self.prefix_str}.h"'
    return CompiledDocument(header=hstr, body=bstr)

  def compile(self) -> CompiledDocument:
    comp_data = CompiledNode()
    for node in self.nodes:
      comp_data = node.compile(comp_data)

    hstr: str = "#pragma once\n\n"
    hstr += "\n".join([f"#include <{imp}>" for imp in self.imports])
    hstr += "\n\n" + self.wrapped_content_ns("\n\n".join(comp_data.header))

    bstr: str = f'#include "{self.prefix_str}.h"\n\n'
    bstr += self.wrapped_content_ns("\n".join(comp_data.body))

    return CompiledDocument(header=hstr, body=bstr)


def main() -> int:
  parser = argparse.ArgumentParser(
    prog="Nightshell config generator",
    description="Generates header and source files from input xml schemas",
    add_help=True,
  )
  parser.add_argument(
    "-j", "--json", action="store_true", help="Generate default json schema"
  )
  parser.add_argument("-c", "--classname", type=str, required=True)
  parser.add_argument(
    "--header", type=str, required=True, help="Header of the main config file"
  )
  parser.add_argument("-i", "--input", action="append", type=str)
  parser.add_argument(
    "-o", "--output", type=str, help="Output path directory (REQUIRED)"
  )
  parser.add_argument(
    "-n", "--namespace", help="Namespace to wrap definitions (OPTIONAL)"
  )
  parser.add_argument(
    "-d",
    "--declarative",
    action="store_true",
    help="Generate declarative (QML) headers",
  )
  parser.add_argument(
    "--noclangd", action="store_true", help="Do not run clangd afterwards"
  )
  args = parser.parse_args()

  output_resolved_path = Path(args.output).resolve()

  try:
    output_resolved_path.mkdir(parents=True, exist_ok=True)
  except FileExistsError:
    return 1
  except PermissionError:
    print("Failed making output directory", file=sys.stderr)
    return 1
  except:
    return 1

  if len(args.input) == 0:
    print("No input files provided.", file=sys.stderr)
    return 1

  ok: bool = True
  for input in args.input:
    if not Path(input).exists():
      print(input + " does not exist", file=sys.stderr)
      ok = False
      break

  if not ok:
    print(
      "Failed compiling: one of the provided input files do not exist.", file=sys.stderr
    )
    return 0

  mainDocument = Document(
    args.classname, args.header, [args.namespace] if args.namespace is not None else []
  )

  def check_tag(node: ET.Element, type: str) -> bool:
    return node.tag == f"{{ns}}{type}"

  def parse_property(node: ET.Element, parent: Node) -> Property:
    if not check_tag(node, "property"):
      raise ValueError("XML node is not of property type")

    name = node.get("name")
    if not name:
      raise ValueError("Property lacks a name attribute.")

    nodetype = node.get("type")
    if not nodetype:
      raise ValueError("Property lacks a type attribute.")

    proptype = get_type_from_str(nodetype)

    prop = Property(name=name, type=proptype, parent=parent)
    parent.document.check_import(prop)  # as in, Document.check_import

    defaultvalue = node.find("{ns}default")
    if defaultvalue is not None:
      if type(proptype) is StringType:
        prop.default = '"' + str(defaultvalue.text).strip('"') + '"'
      else:
        prop.default = defaultvalue.text

    return prop

  def parse_node(node: ET.Element, doc: Document, parent: Node | None = None) -> Node:
    if not check_tag(node, "node"):
      raise ValueError("XML node is not of node type")

    name = node.get("name")
    if not name:
      raise ValueError("Node lacks a name attribute.")

    _node = Node(name=name, parent=parent, document=doc)

    for child in node:
      if check_tag(child, "node"):
        cnode = parse_node(child, doc, _node)
        _node.append_child(cnode)
      elif check_tag(child, "property"):
        cprop = parse_property(child, _node)
        _node.append_prop(cprop)
      else:
        raise ValueError(f"Invalid node detected: {child}")

    return _node

  for input in args.input:
    tree = ET.parse(input)
    root = tree.getroot()
    root_node = parse_node(root, mainDocument)
    mainDocument.append_node(root_node)

  comp_data = mainDocument.compile()

  def get_path_from_doc(doc: Document, suffix: str) -> Path:
    return output_resolved_path.joinpath(f"{doc.prefix_str}{suffix}")

  def write_to_file(path: Path, data: str) -> bool:
    if path.exists():
      with open(path, "r") as f:
        prev = f.read()
        if prev == data:
          return False

    with open(path, "w") as f:
      f.write(data)
    return True

  target_link_list: list[str] = []

  header_path = get_path_from_doc(mainDocument, ".h")
  body_path = get_path_from_doc(mainDocument, ".cpp")
  defs_path = Path(output_resolved_path).joinpath(
    f"{mainDocument.name.lower()}_defs_include.h"
  )
  body_extension_path = Path(output_resolved_path).joinpath(
    f"gen_{mainDocument.name.lower()}_extension.cpp"
  )

  header_changed = write_to_file(header_path, comp_data.header)
  body_changed = write_to_file(body_path, comp_data.body)

  target_link_list.append(str(body_path.absolute()))

  if body_changed:
    if args.noclangd != True:
      result = subprocess.run(
        ["clangd", "--enable-config", "--log=error", f"--check={body_path.absolute()}"],
        capture_output=True,
        text=True,
      )

      if result.returncode != 0:
        print_color("Clangd failed checking generated files:", ConsoleColor.RED)
        print(result.stderr)
        return 1

  write_to_file(defs_path, mainDocument.compile_include_defs())
  write_to_file(body_extension_path, mainDocument.compile_main_class_getter_body())

  target_link_list.append(str(body_extension_path.absolute()))

  ret_dict: JsonObject = {"GENERATED": cast(JsonArray, target_link_list)}

  if args.declarative:
    decl = mainDocument.compile_declarative()
    decl_path_h = output_resolved_path.joinpath(f"qml_{mainDocument.prefix_str}.h")
    write_to_file(decl_path_h, decl.header)
    ret_dict["DECLARATIVE"] = str(decl_path_h.absolute())

  def node_parse_json(node: Node) -> JsonObject:
    jobj: JsonObject = {}
    for child in node.children:
      child_obj = node_parse_json(child)
      jobj[child.name] = child_obj
    for prop in node.properties:
      jobj[prop.name] = prop.default_as_json
    return jobj

  if args.json:
    jdict: JsonObject = {}
    for child in mainDocument.nodes:
      child_obj = node_parse_json(child)
      jdict[child.name] = child_obj
    ret_json_path = output_resolved_path.joinpath(
      f"{toLowerCamelCase(mainDocument.name)}.json"
    )
    with open(ret_json_path, "w") as f:
      json.dump(jdict, f, indent="\t", sort_keys=True)

    ret_dict["JSON_OUTPUT"] = str(ret_json_path.absolute())

  print(json.dumps(ret_dict))

  return 0


if __name__ == "__main__":
  sys.exit(main())
