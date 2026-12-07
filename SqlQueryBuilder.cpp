#include <iostream>
#include "sql_query_builder.h"

int main() {
    SqlSelectQueryBuilder query_builder;

    std::vector<std::string> columns = {
        "name", "phone", "age"
    };

    std::map<std::string, std::string> filters = {
        {"id", "42"},
        {"name", "John"}
    };

 
    query_builder.AddColumns(columns);
    query_builder.AddFrom("students");
    query_builder.AddWhere(filters);

    std::cout << query_builder.BuildQuery() << std::endl;

    return 0;
}